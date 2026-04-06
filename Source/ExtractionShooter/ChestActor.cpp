// Fill out your copyright notice in the Description page of Project Settings.

#include "ChestActor.h"
#include "Components/SphereComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"
#include "CoinGameMode.h"

// Sets default values
AChestActor::AChestActor()
{
    PrimaryActorTick.bCanEverTick = false;

    // ===== Mesh =====
    ChestMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("ChestMesh"));
    RootComponent = ChestMesh;

    // ===== 触发器 =====
    TriggerSphere = CreateDefaultSubobject<USphereComponent>(TEXT("TriggerSphere"));
    TriggerSphere->SetupAttachment(RootComponent);
    TriggerSphere->SetSphereRadius(200.f);

    BlockCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BlockCollision"));
    BlockCollision->SetupAttachment(RootComponent);
    BlockCollision->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    BlockCollision->SetCollisionResponseToAllChannels(ECR_Block);

    // 碰撞设置
    TriggerSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    TriggerSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
    TriggerSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

    // 初始状态
    bPlayerInRange = false;
    bIsOpening = false;
    bOpened = false;
}

void AChestActor::BeginPlay()
{
    Super::BeginPlay();

    TriggerSphere->OnComponentBeginOverlap.AddDynamic(this, &AChestActor::OnBeginOverlap);
    TriggerSphere->OnComponentEndOverlap.AddDynamic(this, &AChestActor::OnEndOverlap);
}

void AChestActor::OnBeginOverlap(UPrimitiveComponent* OverlappedComp,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult)
{
    if (!OtherActor) return;

    if (OtherActor->ActorHasTag("Player") && !bOpened)
    {
        bPlayerInRange = true;
        StartOpen();
    }
}

void AChestActor::OnEndOverlap(UPrimitiveComponent* OverlappedComp,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex)
{
    if (!OtherActor) return;

    if (OtherActor->ActorHasTag("Player"))
    {
        bPlayerInRange = false;
        CancelOpen();
    }
}

void AChestActor::StartOpen()
{
    if (bIsOpening || bOpened) return;

    bIsOpening = true;

    GetWorld()->GetTimerManager().SetTimer(
        OpenTimerHandle,
        this,
        &AChestActor::FinishOpen,
        1.0f,
        false
    );
}

void AChestActor::CancelOpen()
{
    if (!bIsOpening) return;

    GetWorld()->GetTimerManager().ClearTimer(OpenTimerHandle);

    bIsOpening = false;
}

void AChestActor::FinishOpen()
{
    if (!bPlayerInRange)
    {
        bIsOpening = false;
        return;
    }

    bIsOpening = false;
    bOpened = true;

    // ===== 播放动画 =====
    ChestMesh->PlayAnimation(OpenAnimation, false);

    // 延迟后停住
    FTimerHandle Timer;
    GetWorld()->GetTimerManager().SetTimer(Timer, [this]()
        {
            ChestMesh->SetPlayRate(0.f); // 停住
        }, 0.95f, false); // 时间≈动画长度

    // ===== 随机金币 =====

    // 如果你有 CoinSubsystem（推荐）
    /*
    if (UCoinSubsystem* CoinSys = UCoinSubsystem::Get(this))
    {
        CoinSys->AddCoin(Reward);
    }
    */

    int32 Reward = FMath::RandRange(10, 50);

    FVector SpawnLocation = GetActorLocation();

    for (int i = 0; i < 5; i++)
    {
        FVector RandomOffset = FVector(
            FMath::RandRange(-50, 50),
            FMath::RandRange(-50, 50),
            FMath::RandRange(50, 100)
        );

        ACoinPickup* Coin = GetWorld()->SpawnActor<ACoinPickup>(
            CoinClass,
            SpawnLocation + RandomOffset,
            FRotator::ZeroRotator
        );

        if (Coin)
        {
            AActor* Player = UGameplayStatics::GetPlayerPawn(this, 0);
            if (Player)
            {
                Coin->Init(Player->GetActorLocation());
            }
        }
    }

    ACoinGameMode* GM = Cast<ACoinGameMode>(UGameplayStatics::GetGameMode(this));

    if (GM)
    {
        GM->AddCoin(Reward);
    }

    // 没做金币系统，先用打印代替
    UE_LOG(LogTemp, Warning, TEXT("Chest Reward: %d Coins"), Reward);
}
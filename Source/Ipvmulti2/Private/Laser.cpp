#include "Public/Laser.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"
#include "Ipvmulti2.h"
#include "DrawDebugHelpers.h"
#include "Ipvmulti2Character.h"

ALaser::ALaser()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;

    // Components
    BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
    RootComponent = BoxCollision;
    BoxCollision->SetBoxExtent(FVector(50.f, 200.f, 10.f));
    BoxCollision->SetCollisionProfileName(TEXT("Trigger"));
    BoxCollision->SetGenerateOverlapEvents(true);

    LaserMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LaserMesh"));
    LaserMesh->SetupAttachment(RootComponent);
    LaserMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    // Movement defaults
    bIsMoving = false;
    bUseMoveTarget = true;
    MoveTarget = GetActorLocation() + FVector(400.f, 0.f, 0.f); // por defecto un punto a la derecha
    MoveDirection = FVector(1.f, 0.f, 0.f);
    MoveDistance = 300.f;
    MoveSpeed = 200.f;

    bMovingForward = true;

    // Damage defaults
    bDamageOverTime = true;
    DamageAmount = 10.f;
    DamageInterval = 0.5f;
}

#if WITH_EDITOR
void ALaser::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);

    
    UpdateMovementEndpoints();

    
    if (GetWorld())
    {
        DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Red, false, -1.f, 0, 6.f);
        DrawDebugSphere(GetWorld(), EndLocation, 12.f, 8, FColor::Yellow, false, -1.f);
    }
}
#endif

void ALaser::BeginPlay()
{
    Super::BeginPlay();

    UpdateMovementEndpoints();

    
    BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &ALaser::OnBoxBeginOverlap);
    BoxCollision->OnComponentEndOverlap.AddDynamic(this, &ALaser::OnBoxEndOverlap);
}

void ALaser::UpdateMovementEndpoints()
{
    StartLocation = GetActorLocation();

    if (bUseMoveTarget)
    {
        
        EndLocation = MoveTarget;
    }
    else
    {
        if (!MoveDirection.IsNearlyZero())
        {
            EndLocation = StartLocation + MoveDirection.GetSafeNormal() * MoveDistance;
        }
        else
        {
            EndLocation = StartLocation;
        }
    }
}

void ALaser::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!bIsMoving) return;

    FVector Current = GetActorLocation();
    FVector Target = bMovingForward ? EndLocation : StartLocation;
    FVector Dir = Target - Current;
    float Dist = Dir.Size();

    if (Dist > KINDA_SMALL_NUMBER)
    {
        FVector Step = Dir.GetSafeNormal() * MoveSpeed * DeltaTime;
        if (Step.Size() >= Dist)
        {
            SetActorLocation(Target);
            bMovingForward = !bMovingForward;
        }
        else
        {
            SetActorLocation(Current + Step);
        }
    }
    else
    {
        bMovingForward = !bMovingForward;
    }
}

void ALaser::OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                                       UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
                                       bool bFromSweep, const FHitResult& SweepResult)
{
    if (!HasAuthority()) return; 

    if (APawn* Pawn = Cast<APawn>(OtherActor))
    {
        OverlappingPawns.Add(Pawn);

        if (!bDamageOverTime)
        {
            TryApplyDamageToPawn(Pawn);
        }
        else
        {
            if (!GetWorldTimerManager().IsTimerActive(DamageTimerHandle))
            {
                GetWorldTimerManager().SetTimer(DamageTimerHandle, this, &ALaser::DamageTick, DamageInterval, true, 0.f);
            }
        }
    }
}

void ALaser::OnBoxEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                                     UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    if (!HasAuthority()) return;

    if (APawn* Pawn = Cast<APawn>(OtherActor))
    {
        OverlappingPawns.Remove(Pawn);

        if (OverlappingPawns.Num() == 0 && GetWorldTimerManager().IsTimerActive(DamageTimerHandle))
        {
            GetWorldTimerManager().ClearTimer(DamageTimerHandle);
        }
    }
}

void ALaser::DamageTick()
{
    if (!HasAuthority()) return;

    for (APawn* Pawn : OverlappingPawns)
    {
        if (Pawn)
            TryApplyDamageToPawn(Pawn);
    }
}

void ALaser::TryApplyDamageToPawn(APawn* Pawn)
{
    if (!Pawn) return;

    
    if (AIpvmulti2Character* Mirio = Cast<AIpvmulti2Character>(Pawn))
    {
        if (Mirio->IsQuirkActive())
        {
            
            return;
        }
    }

    
    UGameplayStatics::ApplyDamage(Pawn, DamageAmount, nullptr, this, nullptr);

    
    if (GEngine)
    {
        FString Msg = FString::Printf(TEXT("Laser hit %s for %.2f"), *Pawn->GetName(), DamageAmount);
        GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Red, Msg);
    }
}

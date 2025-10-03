#include "DeathZone.h"
#include "Components/BoxComponent.h"
#include "Ipvmulti2Character.h"

ADeathZone::ADeathZone()
{
	PrimaryActorTick.bCanEverTick = true;

	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	RootComponent = BoxCollision;
	BoxCollision->SetBoxExtent(FVector(200.f, 200.f, 200.f));
	BoxCollision->SetCollisionProfileName(TEXT("Trigger"));

	BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &ADeathZone::OnOverlapBegin);
}

void ADeathZone::BeginPlay()
{
	Super::BeginPlay();
}

void ADeathZone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ADeathZone::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (AIpvmulti2Character* Mirio = Cast<AIpvmulti2Character>(OtherActor))
	{
		Mirio->SetActorLocation(Mirio->CheckpointLocation);

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, TEXT("Respawned at Checkpoint!"));
		}
	}
}


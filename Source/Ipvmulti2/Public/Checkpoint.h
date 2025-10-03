#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Checkpoint.generated.h"

class UBoxComponent;

UCLASS()
class IPVMULTI2_API ACheckpoint : public AActor
{
	GENERATED_BODY()
    
public:    
	ACheckpoint();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Checkpoint")
	UBoxComponent* BoxCollision;

	virtual void BeginPlay() override;

	UFUNCTION()
	void OnOverlapBegin(class UPrimitiveComponent* OverlappedComp,
						class AActor* OtherActor,
						class UPrimitiveComponent* OtherComp,
						int32 OtherBodyIndex,
						bool bFromSweep,
						const FHitResult& SweepResult);

public:    
	virtual void Tick(float DeltaTime) override;
};

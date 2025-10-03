#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DeathZone.generated.h"

class UBoxComponent;

UCLASS()
class IPVMULTI2_API ADeathZone : public AActor
{
	GENERATED_BODY()
    
public:    
	ADeathZone();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="DeathZone")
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
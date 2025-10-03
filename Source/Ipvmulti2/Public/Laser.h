// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Laser.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
UCLASS()
class IPVMULTI2_API ALaser : public AActor
{
	GENERATED_BODY()

public:
	
	ALaser();

	protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

#if WITH_EDITOR
    virtual void OnConstruction(const FTransform& Transform) override;
#endif

    // ---------------- Components ----------------
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Laser|Components")
    UBoxComponent* BoxCollision;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Laser|Components")
    UStaticMeshComponent* LaserMesh;

    // ---------------- Movement ----------------
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Laser|Movement")
    bool bIsMoving;
	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Laser|Movement", meta = (MakeEditWidget = "true"))
    bool bUseMoveTarget;

    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Laser|Movement", meta = (MakeEditWidget = "true"))
    FVector MoveTarget;

    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Laser|Movement")
    FVector MoveDirection;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Laser|Movement", meta=(ClampMin="0.0"))
    float MoveDistance;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Laser|Movement", meta=(ClampMin="1.0"))
    float MoveSpeed;

    // Internal endpoints
    FVector StartLocation;
    FVector EndLocation;
    bool bMovingForward;

    // ---------------- Damage ----------------
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Laser|Damage")
    bool bDamageOverTime;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Laser|Damage", meta=(ClampMin="0.01"))
    float DamageInterval;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Laser|Damage")
    float DamageAmount;

    // Timer and overlapping pawns
    FTimerHandle DamageTimerHandle;
    TSet<APawn*> OverlappingPawns;

    // ---------------- Functions ----------------
    UFUNCTION()
    void OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                           UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
                           bool bFromSweep, const FHitResult& SweepResult);

    UFUNCTION()
    void OnBoxEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                         UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

    void DamageTick();
    void TryApplyDamageToPawn(APawn* Pawn);

    
    void UpdateMovementEndpoints();

public:    
    
    UFUNCTION(BlueprintCallable, Category="Laser")
    void ForceRecomputeEndpoints() { UpdateMovementEndpoints(); }
};

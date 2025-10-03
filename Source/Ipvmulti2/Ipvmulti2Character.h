#pragma once

#include "CoreMinimal.h"
#include "InputMappingContext.h"
#include "GameFramework/Character.h"
#include "Interfaces/OnlineSessionDelegates.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "Logging/LogMacros.h"
#include "Ipvmulti2Character.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputAction;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

/**
 * A simple player-controllable third person character
 * Implements a controllable orbiting camera
 */
UCLASS(abstract)
class AIpvmulti2Character : public ACharacter
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
	
protected:
	
	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* LookAction;

	/** Mouse Look Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MouseLookAction;

	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* QuirkAction;

	// ------------------------- Health -------------------------
	UPROPERTY(EditDefaultsOnly, Category="Health")
	float MaxHealth;

	UPROPERTY(ReplicatedUsing=OnRep_CurrentHealth)
	float CurrentHealth;

	UFUNCTION()
	void OnRep_CurrentHealth();

	UFUNCTION(BlueprintNativeEvent, Category="Health")
	void OnHealthUpdate();

	UFUNCTION(BlueprintCallable, Category="Health")
	void SetCurrentHealth(float healthValue);

	virtual float TakeDamage(float DamageTaken, struct FDamageEvent const& DamageEvent, 
							 AController* EventInstigator, AActor* DamageCauser) override;

	// Input handling functions
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void HandleDeath();

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void BeginPlay() override;
	

	// ------------------------- Quirk Permeate -------------------------
	UPROPERTY(Replicated)
	bool bIsQuirkActive;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Quirk")
	float QuirkDuration; 

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Quirk")
	float QuirkCooldown; 

	FTimerHandle QuirkTimerHandle;
	FTimerHandle CooldownTimerHandle;

	bool bCanActivateQuirk;

	void ActivateQuirk();
	void DeactivateQuirk();

	UFUNCTION(Server, Reliable)
	void ServerActivateQuirk();

	UFUNCTION(Server, Reliable)
	void ServerDeactivateQuirk(bool bManual);

	void ServerDeactivateQuirk_Auto();

	void ResetQuirkCooldown();

public:

	/** Constructor */
	AIpvmulti2Character();
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(BlueprintReadWrite, Category="Checkpoint")
	FVector CheckpointLocation;

    
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="Quirk")
	bool IsQuirkActive() const { return bIsQuirkActive; }
	
	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles look inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoLook(float Yaw, float Pitch);

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();

	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }

	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }

	UFUNCTION(BlueprintPure, Category="Health")
	FORCEINLINE float GetCurrentHealth() const { return CurrentHealth; }

	UFUNCTION(BlueprintPure, Category="Health")
	FORCEINLINE float GetMaxHealth() const { return MaxHealth; }

	IOnlineSessionPtr OnlineSessionInterface;

protected:
	UFUNCTION(BlueprintCallable)
	void CreateGameSession();
	
	//Callbacks
	void OnCreateSessionComplete(FName SessionName, bool bWasSuccess);

private:

	//Delegate
	FOnCreateSessionCompleteDelegate CreateSessionCompleteDelegate;
};

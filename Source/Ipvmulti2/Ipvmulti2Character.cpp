#include "Ipvmulti2Character.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Ipvmulti2.h"
#include "OnlineSubsystem.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "OnlineSessionSettings.h"
#include "Net/UnrealNetwork.h"


AIpvmulti2Character::AIpvmulti2Character():
CreateSessionCompleteDelegate(FOnCreateSessionCompleteDelegate::CreateUObject(this,&ThisClass::OnCreateSessionComplete))
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
	
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
	

	// ------------------------- Salud -------------------------
	MaxHealth = 100.f;
	CurrentHealth = MaxHealth;

	// ------------------------- Quirk -------------------------
	bIsQuirkActive = false;
	bCanActivateQuirk = true;
	QuirkDuration = 5.f;
	QuirkCooldown = 3.f;

	//-------------------Online Subsystem------------------------
	IOnlineSubsystem*OnlineSubsystem=IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		OnlineSessionInterface=OnlineSubsystem->GetSessionInterface();

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1,10.f,FColor::Purple,
				FString::Printf(TEXT("Found OnlineSubsystem %s"), *OnlineSubsystem->GetSubsystemName().ToString()));
		}
	}

}

void AIpvmulti2Character::BeginPlay()
{
	Super::BeginPlay();
	

	CheckpointLocation = GetActorLocation();
}



void AIpvmulti2Character::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{

	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AIpvmulti2Character::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AIpvmulti2Character::Look);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AIpvmulti2Character::Look);

		EnhancedInputComponent->BindAction(QuirkAction, ETriggerEvent::Started, this, &AIpvmulti2Character::ActivateQuirk);
		
	}
	else
	{
		UE_LOG(LogIpvmulti2, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AIpvmulti2Character::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void AIpvmulti2Character::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void AIpvmulti2Character::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void AIpvmulti2Character::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AIpvmulti2Character::DoJumpStart()
{
	// signal the character to jump
	Jump();
}

void AIpvmulti2Character::DoJumpEnd()
{
	// signal the character to stop jumping
	StopJumping();
}

// ------------------------- Salud -------------------------
void AIpvmulti2Character::OnRep_CurrentHealth()
{
    OnHealthUpdate();
}

void AIpvmulti2Character::OnHealthUpdate_Implementation()
{
    if (IsLocallyControlled())
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Blue, FString::Printf(TEXT("Health: %f"), CurrentHealth));
        if (CurrentHealth <= 0)
            GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, TEXT("DEAD"));
    }

    if (HasAuthority() && CurrentHealth <= 0.f)
        HandleDeath();
}

void AIpvmulti2Character::SetCurrentHealth(float healthValue)
{
    if (HasAuthority())
    {
        CurrentHealth = FMath::Clamp(healthValue, 0.f, MaxHealth);
        OnHealthUpdate();
    }
}

float AIpvmulti2Character::TakeDamage(float DamageTaken, FDamageEvent const& DE, AController* I, AActor* C)
{
    float Applied = Super::TakeDamage(DamageTaken, DE, I, C);
    if (Applied > 0.f && HasAuthority())
        SetCurrentHealth(CurrentHealth - Applied);
    return Applied;
}

void AIpvmulti2Character::HandleDeath()
{
    if (USkeletalMeshComponent* Skel = GetMesh())
    {
        Skel->SetSimulatePhysics(true);
        Skel->SetCollisionProfileName(TEXT("Ragdoll"));
    }
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        DisableInput(PC);
    }
}

// ------------------------- Quirk -------------------------
void AIpvmulti2Character::ActivateQuirk()
{
    
    if (bIsQuirkActive)
    {
        
        ServerDeactivateQuirk(true);
    }
    
    else if (bCanActivateQuirk)
    {
        
        ServerActivateQuirk();
    }
}

void AIpvmulti2Character::ServerActivateQuirk_Implementation()
{
    
    if (bIsQuirkActive || !bCanActivateQuirk) return;

    bIsQuirkActive = true;
    bCanActivateQuirk = false;

    GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Purple, TEXT("Quirk Activated!"));

    
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);

    
    GetWorldTimerManager().SetTimer(QuirkTimerHandle, this, &AIpvmulti2Character::ServerDeactivateQuirk_Auto, QuirkDuration, false);
}

void AIpvmulti2Character::ServerDeactivateQuirk_Auto()
{
    ServerDeactivateQuirk(false);
}

void AIpvmulti2Character::ServerDeactivateQuirk_Implementation(bool bManual)
{
    if (!bIsQuirkActive) return;

    bIsQuirkActive = false;

    GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Purple, TEXT("Quirk Deactivated!"));

    
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block);

    
    if (bManual)
    {
        GetWorldTimerManager().ClearTimer(QuirkTimerHandle);
    }

    
    GetWorldTimerManager().SetTimer(CooldownTimerHandle, this, &AIpvmulti2Character::ResetQuirkCooldown, QuirkCooldown, false);
}

void AIpvmulti2Character::ResetQuirkCooldown()
{
    bCanActivateQuirk = true;
    GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green, TEXT("Quirk Ready!"));
}

// ------------------------- Replication -------------------------
void AIpvmulti2Character::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AIpvmulti2Character, CurrentHealth);
    DOREPLIFETIME(AIpvmulti2Character, bIsQuirkActive);
}

void AIpvmulti2Character::CreateGameSession()
{
	if (!OnlineSessionInterface.IsValid()) return;
	 FNamedOnlineSession*ExistingSession = OnlineSessionInterface->GetNamedSession(NAME_GameSession);
	if (ExistingSession)
	{
		OnlineSessionInterface->DestroySession(NAME_GameSession);
	}
	//Detegate-List
	OnlineSessionInterface->AddOnCreateSessionCompleteDelegate_Handle(CreateSessionCompleteDelegate);
	//CreateSession
	TSharedPtr<FOnlineSessionSettings> SessionSettings=MakeShareable(new FOnlineSessionSettings());
	SessionSettings->bIsLANMatch=false;
	SessionSettings->NumPublicConnections=4;
	SessionSettings->bAllowJoinInProgress = true;
	SessionSettings->bAllowJoinViaPresence=true;
	SessionSettings->bShouldAdvertise=true;
	SessionSettings->bUsesPresence=true;

	const ULocalPlayer* LocalPlayer=GetWorld()->GetFirstLocalPlayerFromController();

	OnlineSessionInterface->CreateSession(*LocalPlayer->GetPreferredUniqueNetId(),NAME_GameSession,*SessionSettings);
}

void AIpvmulti2Character::OnCreateSessionComplete(FName SessionName, bool bWasSuccess)
{
	if(bWasSuccess)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(
				-1,
				15.f,
				FColor::Blue,
				FString::Printf(TEXT("Created Session %s"), *SessionName.ToString())
			);
		}
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(
			-1,
			15.f,
			FColor::Red,
			FString(TEXT("Create Session Failed"))
		);
	}
}



#include "MyPlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "MyPawn.h"
#include <EnhancedInputDeveloperSettings.h>

AMyPlayerController::AMyPlayerController() {}




void AMyPlayerController::BeginPlay()
{
	Super::BeginPlay();

	
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		if (InputMappingContext)
		{
			Subsystem->AddMappingContext(InputMappingContext, 0);
		}
	}
}

void AMyPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InputComponent))
	{
		AMyPawn* ControlledPawn = Cast<AMyPawn>(GetPawn());
		if (!ControlledPawn) return;

		if (IA_Move)
			EIC->BindAction(IA_Move, ETriggerEvent::Triggered, ControlledPawn, &AMyPawn::Move);

		if (IA_Look)
			EIC->BindAction(IA_Look, ETriggerEvent::Triggered, ControlledPawn, &AMyPawn::Look);

		if (IA_Jump)
		{
			EIC->BindAction(IA_Jump, ETriggerEvent::Started, ControlledPawn, &AMyPawn::StartJump);
			EIC->BindAction(IA_Jump, ETriggerEvent::Completed, ControlledPawn, &AMyPawn::StopJump);
		}

		if (IA_Sprint)
		{
			EIC->BindAction(IA_Sprint, ETriggerEvent::Started, ControlledPawn, &AMyPawn::StartSprint);
			EIC->BindAction(IA_Sprint, ETriggerEvent::Completed, ControlledPawn, &AMyPawn::StopSprint);
		}
	}
}

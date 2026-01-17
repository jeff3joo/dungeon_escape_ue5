// Fill out your copyright notice in the Description page of Project Settings.


#include "TriggerComponent.h"

// Sets default values for this component's properties
UTriggerComponent::UTriggerComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


void UTriggerComponent::BeginPlay()
{
	Super::BeginPlay();

	if (!IsPressurePlate) {
		UE_LOG(LogTemp, Display, TEXT("PressurePlate is turned off so Trigger Mechanism not Activated"));
		return;
	}


	if (!MoveActor)
	{
		UE_LOG(LogTemp, Display, TEXT("There is no Move Actor Selected"))
		return;
	}
	
	Mover = MoveActor->FindComponentByClass<UMover>();
	if (!Mover) {
		UE_LOG(LogTemp, Display, TEXT("There is no MoveeComponent found in selectod Actor."))
		return;
	}

	OnComponentBeginOverlap.AddDynamic(this, &UTriggerComponent::OnOverlapBegin);
	OnComponentEndOverlap.AddDynamic(this, &UTriggerComponent::OnOverlapEnd);
}

void UTriggerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UTriggerComponent::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && !OtherActor->ActorHasTag("PressurePlateActivator")) return;
	ActorsOnTrigger++;
	if (IsTriggered) return;
	Trigger(true);
}

void UTriggerComponent::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor && !OtherActor->ActorHasTag("PressurePlateActivator")) return;
	ActorsOnTrigger--;
	if (!IsTriggered || ActorsOnTrigger) return;
	Trigger(false);
}

void UTriggerComponent::Trigger(bool TriggerValue)
{
	if (!Mover) return;
	IsTriggered = TriggerValue;
	Mover->SetShouldMove(IsTriggered);
}
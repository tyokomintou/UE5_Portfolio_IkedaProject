// Fill out your copyright notice in the Description page of Project Settings.


#include "InteractiveObject.h"
#include "Components/StaticMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "TriggerActor.h"

// Sets default values
AInteractiveObject::AInteractiveObject()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	ObjectMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ObjectMesh"));
	RootComponent = ObjectMesh;

	InformationWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("InformationWidget"));
	InformationWidget->SetupAttachment(RootComponent);
	InformationWidget->SetRelativeLocation(FVector(0.0f, 0.0f, 100.0f));
	InformationWidget->SetVisibility(false);
	InformationWidget->SetWidgetSpace(EWidgetSpace::Screen);

}

// Called when the game starts or when spawned
void AInteractiveObject::BeginPlay()
{
	Super::BeginPlay();

	if (TriggerActor) {
		TriggerActor->OnTriggerStateChanged.AddDynamic(this, &AInteractiveObject::HandleTriggerStateChanged);
	}
}

// Called every frame
void AInteractiveObject::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AInteractiveObject::InteractEKey_Implementation(AActor* Interactor) {
	if (!bIsOverlapTrigger || !bIsLookedAt ) return;

	bIsActivated = !bIsActivated;
	OnInteractiveObjectStateChanged.Broadcast(this, bIsActivated);
}

void AInteractiveObject::BeginFocus_Implementation() {
	bIsLookedAt = true;
	UpdateWidgetVisibility();
}

void AInteractiveObject::EndFocus_Implementation() {
	bIsLookedAt = false;
	UpdateWidgetVisibility();
}

void AInteractiveObject::HandleTriggerStateChanged(bool bIsTriggered) {
	bIsOverlapTrigger = bIsTriggered;
	UpdateWidgetVisibility();
}

void AInteractiveObject::UpdateWidgetVisibility() {
	if (!InformationWidget) return;

	const bool bShouldShow = (bIsOverlapTrigger && bIsLookedAt);
	InformationWidget->SetVisibility(bShouldShow);

}
// Fill out your copyright notice in the Description page of Project Settings.


#include "TriggerActor.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Character.h"

// Sets default values
ATriggerActor::ATriggerActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	RootComponent = TriggerBox;
	TriggerBox->SetBoxExtent(FVector(100.0f, 100.0f, 100.0f));
	TriggerBox->SetCollisionProfileName(TEXT("Ttigger"));

}

// Called when the game starts or when spawned
void ATriggerActor::BeginPlay()
{
	Super::BeginPlay();
	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ATriggerActor::OnOverlapBegin);
	TriggerBox->OnComponentEndOverlap.AddDynamic(this, &ATriggerActor::OnOverlapEnd);
}

// Called every frame
void ATriggerActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ATriggerActor::SetTriggerEnabled(bool bEnable)
{
	if (bIsEnabled == bEnable) return;

	bIsEnabled = bEnable;

	if (TriggerBox)
	{
		if (bIsEnabled)
		{
			TriggerBox->UpdateOverlaps();
		}
		else
		{
			OnTriggerStateChanged.Broadcast(false);
		}
	}
}

void ATriggerActor::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (!bIsEnabled) return;

	if (OtherActor && OtherActor != this) {
		UpdateTriggerState();
	}
}

void ATriggerActor::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor && OtherActor != this) {
		UpdateTriggerState();
	}
}

void ATriggerActor::UpdateTriggerState() {
	TArray<UPrimitiveComponent*> OverlappingComps;
	TriggerBox->GetOverlappingComponents(OverlappingComps);
	bool bHasValidObject = false;

	for (UPrimitiveComponent* Comp : OverlappingComps) {
		if (!Comp || Comp->GetOwner() == this) continue;
		if (Comp->GetOwner()->IsA<ACharacter>() || Comp->IsSimulatingPhysics()) {
			bHasValidObject = true;
			break;
		}
	}
	if (bCurrentState != bHasValidObject) {
		bCurrentState = bHasValidObject;
		OnTriggerStateChanged.Broadcast(bCurrentState);
	}
}
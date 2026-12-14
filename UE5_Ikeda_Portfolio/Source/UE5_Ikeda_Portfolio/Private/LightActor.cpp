// Fill out your copyright notice in the Description page of Project Settings.


#include "LightActor.h"
#include "Engine/Light.h"
#include "Components/LightComponent.h"

ALightActor::ALightActor() {
	PrimaryActorTick.bCanEverTick = false;
}

void ALightActor::BeginPlay() {
	Super::BeginPlay();
	if (bIsStartShine) {
		OnLight();
	}
	else {
		OffLight();
	}
	
}

void ALightActor::OnTriggerSuccess() {
	Super::OnTriggerSuccess();

	if (bIsStartShine) {
		OffLight();
	}
	else {
		OnLight();
	}
}

void ALightActor::OnTriggerFail() {
	Super::OnTriggerFail();

	if (bIsStartShine) {
		OnLight();
	}
	else {
		OffLight();
	}
}

void ALightActor::OnLight() {
	bIsOn = true;
	for (ALight* LightActor : TargetLights) {
		if (LightActor && LightActor->GetLightComponent()) {
			LightActor->GetLightComponent()->SetVisibility(true);
		}
	}
}

void ALightActor::OffLight() {
	bIsOn = false;
	for (ALight* LightActor : TargetLights) {
		if (LightActor && LightActor->GetLightComponent()) {
			LightActor->GetLightComponent()->SetVisibility(false);
		}
	}
}
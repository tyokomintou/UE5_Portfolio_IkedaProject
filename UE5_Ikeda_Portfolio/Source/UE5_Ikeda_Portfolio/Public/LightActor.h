// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InteractiveActorBase.h"
#include "LightActor.generated.h"

class ALight;
/**
 * 
 */
UCLASS()
class UE5_IKEDA_PORTFOLIO_API ALightActor : public AInteractiveActorBase
{
	GENERATED_BODY()

public:
	ALightActor();

private:
	bool bIsOn = false;

protected:
	UPROPERTY(EditInstanceOnly, Category = "Light")
	TArray<ALight*> TargetLights;

	UPROPERTY(EditInstanceOnly, Category = "Light")
	bool bIsStartShine = false;

	virtual void BeginPlay() override;

	virtual void OnTriggerSuccess() override;
	virtual void OnTriggerFail() override;

	void OnLight();
	void OffLight();
	
};

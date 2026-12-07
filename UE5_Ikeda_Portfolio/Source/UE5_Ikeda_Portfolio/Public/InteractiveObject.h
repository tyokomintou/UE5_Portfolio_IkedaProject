// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "InteractiveObject.generated.h"

class AInteractiveObject;
class UStaticMeshComponent;
class UWidgetComponent;
class ATriggerActor;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnInteractiveObjectStateChanged, AInteractiveObject*, InteractiveObjectActor, bool, bNewState);

UCLASS()
class UE5_IKEDA_PORTFOLIO_API AInteractiveObject : public AActor, public IInteractableInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AInteractiveObject();

	virtual void InteractEKey_Implementation(AActor* Interactor) override;
	virtual void BeginFocus_Implementation( ) override;
	virtual void EndFocus_Implementation( ) override;

	bool IsActivated() const { return bIsActivated; }

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnInteractiveObjectStateChanged OnInteractiveObjectStateChanged;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* ObjectMesh;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UWidgetComponent* InformationWidget;

	UPROPERTY(EditAnywhere, Category = "Trigger")
	ATriggerActor* TriggerActor;

	UPROPERTY(EditAnywhere, Category = "Interact")
	bool bIsActivated = false;


private:
	bool bIsOverlapTrigger = false;
	bool bIsLookedAt = false;

	UFUNCTION()
	void HandleTriggerStateChanged(bool bIsTriggered);

	void UpdateWidgetVisibility();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};

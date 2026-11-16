// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "PortableActor.generated.h"

UCLASS()
class UE5_IKEDA_PORTFOLIO_API APortableActor : public AActor, public IInteractableInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APortableActor();

	virtual void Interact_Implementation( AActor* Interactor ) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY( VisibleAnywhere, Category = "PortableComponents" )
	UStaticMeshComponent* ObjectMesh;

	UPROPERTY(EditAnywhere, Category = "Portable|Mesh")
	UStaticMesh* CustomMesh;

	UPROPERTY(EditAnywhere, Category = "Portable|Material")
	UMaterialInterface* CustomMaterial;

	virtual void OnConstruction(const FTransform& Transform) override;
	bool bIsOn = false;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
};

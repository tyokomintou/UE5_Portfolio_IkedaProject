// Fill out your copyright notice in the Description page of Project Settings.

#include "PhysicsEngine/PhysicsHandleComponent.h"
#include "PortableActor.h"

// Sets default values
APortableActor::APortableActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	ObjectMesh = CreateDefaultSubobject<UStaticMeshComponent>( TEXT("ObjectMesh" ));
	RootComponent = ObjectMesh;
	ObjectMesh->SetSimulatePhysics( true );

}

// Called when the game starts or when spawned
void APortableActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void APortableActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void APortableActor::Interact_Implementation( AActor* Interactor ) {
	if ( !Interactor ) return;

	UPhysicsHandleComponent* PhysicsHandle = Interactor->FindComponentByClass<UPhysicsHandleComponent>( );
	if ( !PhysicsHandle ) return;

	if ( !bIsOn ) {
		PhysicsHandle->GrabComponentAtLocationWithRotation(
			ObjectMesh,
			NAME_None,
			ObjectMesh->GetComponentLocation( ),
			ObjectMesh->GetComponentRotation( )
		);
		bIsOn = true;
	} else {
		PhysicsHandle->ReleaseComponent( );
		bIsOn = false;
	}
}
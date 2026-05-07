// Fill out your copyright notice in the Description page of Project Settings.


#include "CustomPhysicsObject.h"

// Sets default values
ACustomPhysicsObject::ACustomPhysicsObject()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//create static mesh component
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh Visual Component"));
	UStaticMesh* cubeMesh = ConstructorHelpers::FObjectFinder<UStaticMesh>(TEXT("StaticMesh'/Engine/BasicShapes/Cube.Cube'")).Object;
	StaticMesh->SetStaticMesh(cubeMesh); //set static mesh component to cube
	RootComponent = StaticMesh; //set cube mesh as root component

	CollisionComponent = CreateDefaultSubobject<UCustomPhysics>(TEXT("Physics Component")); //create collision component
	
}

// Called when the game starts or when spawned
void ACustomPhysicsObject::BeginPlay()
{
	Super::BeginPlay();

	//set mesh to correct size
	StaticMesh->SetWorldScale3D(FVector(StartScale, StartScale, StartScale));
	
	//set up collision bounding box
	CollisionComponent->InitializeBoundingBox(StartScale);
}

// Called every frame
void ACustomPhysicsObject::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

UCustomPhysics* ACustomPhysicsObject::GetCollisionComponent()
{
	return CollisionComponent;
}



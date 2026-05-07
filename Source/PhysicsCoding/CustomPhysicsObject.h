// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Components/StaticMeshComponent.h"
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CustomPhysics.h"
#include "CustomPhysicsObject.generated.h"

class ACustomPhysicsObject;

UCLASS()
class PHYSICSCODING_API ACustomPhysicsObject : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACustomPhysicsObject();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float StartScale = 3.0f; //starting 3D scale of the cube

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Components, meta = ( AllowPrivateAccess = "true" ) )
	UStaticMeshComponent* StaticMesh; //visual representation of the object

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Components, meta = ( AllowPrivateAccess = "true" ) )
	UCustomPhysics* CollisionComponent; //physics/collision component

	UFUNCTION(BlueprintCallable)
	UCustomPhysics* GetCollisionComponent();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;



public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;


};

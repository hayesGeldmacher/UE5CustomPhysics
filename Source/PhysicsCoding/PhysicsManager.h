// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CustomPhysics.h"
#include "Kismet/GameplayStatics.h"
#include "CustomPhysicsObject.h"
#include "PhysicsManager.generated.h"


USTRUCT(BlueprintType)
struct FPhysicsPair
{
	GENERATED_BODY();

		FPhysicsPair()
		{
			PhysicsObjectA = nullptr;
			PhysicsObjectB = nullptr;
		}
		FPhysicsPair(UCustomPhysics* A, UCustomPhysics* B)
		{
			PhysicsObjectA = A;
			PhysicsObjectB = B;
		}

	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCustomPhysics* PhysicsObjectA;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCustomPhysics* PhysicsObjectB;
	
};


class ACustomPhysicsObject;

UCLASS()
class PHYSICSCODING_API APhysicsManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APhysicsManager();


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Components, meta = ( AllowPrivateAccess = "true" ) )
	UCustomPhysics* CollisionComponentA;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Components, meta = ( AllowPrivateAccess = "true" ) )
	ACustomPhysicsObject* PhysicsObjectA;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Components, meta = ( AllowPrivateAccess = "true" ) )
	UCustomPhysics* CollisionComponentB;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Components, meta = ( AllowPrivateAccess = "true" ) )
	ACustomPhysicsObject* PhysicsObjectB;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool DisplayValues = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = ( AllowPrivateAccess = "true" ))
	TArray<FPhysicsPair> PhysicsPairs;

	


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	float CurrentTime = 0.0f;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "Collision")
	bool CheckCollision(UCustomPhysics* ColliderA, UCustomPhysics* ColliderB);

	UFUNCTION(BlueprintCallable, Category = "Collision")
	void ResolveCollision(UCustomPhysics* ColliderA, UCustomPhysics* ColliderB);

	UFUNCTION(BlueprintCallable, Category = "Collision")
	float GetMinimum(float numA, float numB);

	UFUNCTION(BlueprintCallable, Category = "Collision")
	float GetMaximum(float numA, float numB);

	UFUNCTION(BlueprintCallable, Category = "Initialization")
	void CreatePhysicsPairs();

};

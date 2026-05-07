// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ColiderInfo.h"
#include "CustomPhysics.generated.h"

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PHYSICSCODING_API UCustomPhysics : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UCustomPhysics();

	AActor* ParentObject;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Position; //position of the object

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Acceleration = 3.0f; //how fast is the object moving

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Velocity; //how fast is the object increase speed

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bConstantVelocity = false; //should object lose velocity as it moves

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bGravityOn = true; //should object fall with gravity

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Gravity = 9.8f; // rate of gravity applied to the object

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DecelRate =  0.99f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxVelocityZ = 1000.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxVelocityY = 1000.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxVelocityX = 1000.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MinVelocity = 10.0f;

	float StartScale = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FColliderInfo Coll;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UFUNCTION(Category = "Debug")
	void DrawCollisionBox();
	
	UFUNCTION(Category = "Phyics")
	void PhysicsUpdate(float deltaTime);

	UFUNCTION(Category = "Physics")
	void LimitVelocity();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float GravityVelocity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float TerminalVelocity = 15000.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool Moving = true; //is the object currently moving?

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float MaxBoxColorTimer = 0.45f; //how long the box should be set to the collided color before resetting

	bool bChangedBoxColor = false; //is the box currently the "collided" color
	float BoxColorTimer = 0; //how long as the box been set to "collided" color
	FColor BoxColor = FColor::Blue; // current box color
	
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(Category = "Collision")
	void InitializeBoundingBox(const float scale);

	UFUNCTION(BlueprintCallable, Category = "Physics")
	void ApplyUpwardForce();
	
	UFUNCTION(BlueprintCallable, Category = "Physics")
	void ApplyHorizontalForce();
	
	UFUNCTION(BlueprintCallable, Category = "Physics")
	void AddVelocity(float NewVelocityX, float NewVelocityY, float NewVelocityZ);
	
	UFUNCTION(BlueprintCallable, Category = "Collision")
	void MoveObject(float MoveAmountX, float MoveAmountY, float MoveAmountZ);

	UFUNCTION(BlueprintCallable, Category = "Collision")
	void ResetVelocityAxis(bool ResetX, bool ResetY, bool ResetZ);

	UFUNCTION(BlueprintCallable, Category = "Collision")
	void ChangeBoxColor(bool SetCollidedColor);
};

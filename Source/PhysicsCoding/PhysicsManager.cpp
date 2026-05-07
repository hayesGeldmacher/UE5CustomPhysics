// Fill out your copyright notice in the Description page of Project Settings.


#include "PhysicsManager.h"





// Sets default values
APhysicsManager::APhysicsManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void APhysicsManager::BeginPlay()
{
	Super::BeginPlay();
	CreatePhysicsPairs();
	CollisionComponentA  = PhysicsObjectA->CollisionComponent;
	CollisionComponentB =  PhysicsObjectB->CollisionComponent;
}

void APhysicsManager::CreatePhysicsPairs()
{
	//get the world 
	UWorld* World = GetWorld();

	//create a list of actors 
	TArray<AActor*> Actors = TArray<AActor*>();
	TSubclassOf<ACustomPhysicsObject> classToFind = ACustomPhysicsObject::StaticClass();

	//populate list with all custom physics objects
	UGameplayStatics::GetAllActorsOfClass(World, classToFind, Actors );
	int ActorSize = Actors.Num();
	
	TArray<UCustomPhysics*> PhysicsObjects;
	for (AActor* Actor: Actors)
	{
		ACustomPhysicsObject* Object = Cast<ACustomPhysicsObject>(Actor);
		PhysicsObjects.Push(Object->GetCollisionComponent());
	}

	//create list of all combinations of physics objects in the scene
	for (int i = 0; i < PhysicsObjects.Num() - 1; i++)
	{
		UCustomPhysics* Physics = PhysicsObjects[i];
		for (int j = i + 1; j < PhysicsObjects.Num(); j++)
		{
			PhysicsPairs.Push(FPhysicsPair(PhysicsObjects[i], PhysicsObjects[j]));
		}
	}
}

// Called every frame
void APhysicsManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//wait 0.2 seconds before checking collision, allows all physics objects time to initialize
	if(CurrentTime >= 0.2f){
		//first check for collisions

		for (FPhysicsPair Pair : PhysicsPairs)
		{
			if(CheckCollision(Pair.PhysicsObjectA, Pair.PhysicsObjectB)){
				//if collisions, resolve
				Pair.PhysicsObjectA->ChangeBoxColor(true);
				Pair.PhysicsObjectB->ChangeBoxColor(true);
				ResolveCollision(Pair.PhysicsObjectA, Pair.PhysicsObjectB);
			}
		}
	}
	else{CurrentTime += DeltaTime;} //increase time until wait threshold is met
}

//helper function to get the minimum float between two floats
float APhysicsManager::GetMinimum(float numA, float numB){
	
	if(numA < numB){
		return numA;
	}
	else{return numB;};
}

//helper function to get the maximum float between two floats
float APhysicsManager::GetMaximum(float numA, float numB){
	
	if(numA < numB){
		return numB;
	}
	else{return numA;};
}

//resolves collisions between two physics objects
void APhysicsManager::ResolveCollision(UCustomPhysics* ColliderA, UCustomPhysics* ColliderB){

	//pick the object to move based on StartScale
	UCustomPhysics* resolveCollider = ColliderA;
	UCustomPhysics* stillCollider = ColliderB;
	if (ColliderA->StartScale > ColliderB->StartScale) //object with smaller scale will be pushed
	{
		resolveCollider = ColliderB;
		stillCollider = ColliderA;
	}
	//if each object has the same StartScale, choose moved object based on velocity
	else if (ColliderA->StartScale == ColliderB->StartScale)
	{
		if (ColliderA->Velocity.Size() > ColliderB->Velocity.Size()) //object with less velocity will be moved
		{
			resolveCollider = ColliderB;
			stillCollider = ColliderA;
		}
	}
	
	//get the distance objects are overlapping on each axis
	float OverlapX = GetMinimum(ColliderA->Coll.MaxCornerX, ColliderB->Coll.MaxCornerX) - GetMaximum(ColliderA->Coll.MinCornerX, ColliderB->Coll.MinCornerX);
	float OverlapY = GetMinimum(ColliderA->Coll.MaxCornerY, ColliderB->Coll.MaxCornerY) - GetMaximum(ColliderA->Coll.MinCornerY, ColliderB->Coll.MinCornerY);
	float OverlapZ = GetMinimum(ColliderA->Coll.MaxCornerZ, ColliderB->Coll.MaxCornerZ) - GetMaximum(ColliderA->Coll.MinCornerZ, ColliderB->Coll.MinCornerZ);

	
	//determine the resolve axis based on minimum overlap
	int ResolveAxis; //0 for x, 1 for y, 2 for Z
	if(OverlapX < OverlapY){ //if x less than y
		if(OverlapX < OverlapZ){ResolveAxis = 0;} //if x less than z, x is lowest
		else{ResolveAxis = 2;}//else, z is lowest
	}
	else if(OverlapY < OverlapZ){ResolveAxis = 1;}
	else{ResolveAxis = 2;}

FVector BounceAxis = FVector(0.0f, 0.0f, 0.0f); //how far will resolved object bounce off still object
FVector MoveAxis; //how far will the resolved object be moved away from the still object

	//resolve on Y
	if(ResolveAxis==1){
		if(resolveCollider->Position.Y < stillCollider->Position.Y){
			//push A back
			MoveAxis.Y = -OverlapY;
			BounceAxis = FVector(0, FMath::Abs(resolveCollider->Velocity.Y) * -1.0f, 0);
		}
		else{
				MoveAxis.Y = OverlapY;
			BounceAxis = FVector(0, FMath::Abs(resolveCollider->Velocity.Y), 0);
		}//push A forward
		resolveCollider->ResetVelocityAxis(false, true, false);

	}
	//resolve on Z
	else if(ResolveAxis==2){
		if(resolveCollider->Position.Z < stillCollider->Position.Z){
			//push A down
			MoveAxis.Z = -OverlapZ;
			BounceAxis = FVector(0, 0, FMath::Abs(resolveCollider->Velocity.Z) * -1.0f);
		}
		else{
				//push A up
				MoveAxis.Z = OverlapZ;
			BounceAxis = FVector(0, 0, FMath::Abs(resolveCollider->Velocity.Z));
		}
		resolveCollider->ResetVelocityAxis(false, false, true);
	}
	//resolve on X
	else{
		
		if(resolveCollider->Position.X < stillCollider->Position.X){
			//push A left
			MoveAxis.X = -OverlapX;
			BounceAxis = FVector(FMath::Abs(resolveCollider->Velocity.X) * -1.0f, 0, 0);
		}
		else{
				//push A right
				MoveAxis.X = OverlapX;
			BounceAxis = FVector(FMath::Abs(resolveCollider->Velocity.X), 0, 0);
			}
		resolveCollider->ResetVelocityAxis(true, false, false);
		
	}

	//move object 
	resolveCollider->MoveObject(MoveAxis.X, MoveAxis.Y, MoveAxis.Z);

	//if velocity is not constant, halve the velocity of bounce
	if (!resolveCollider->bConstantVelocity){BounceAxis *= 0.5f;}
	resolveCollider->AddVelocity(BounceAxis.X, BounceAxis.Y, BounceAxis.Z);
}

//check for collision between objects
bool APhysicsManager::CheckCollision(UCustomPhysics* ColliderA, UCustomPhysics* ColliderB){
	
	//first check for overlap on X axis
	if(ColliderB->Coll.MinCornerX <= ColliderA->Coll.MaxCornerX && ColliderA->Coll.MaxCornerX <= ColliderB->Coll.MaxCornerX || ColliderA->Coll.MinCornerX <= ColliderB->Coll.MaxCornerX && ColliderB->Coll.MaxCornerX <= ColliderA->Coll.MaxCornerX){

		//check for overlap on Y axis
		if(ColliderB->Coll.MinCornerY <= ColliderA->Coll.MaxCornerY && ColliderA->Coll.MaxCornerY <= ColliderB->Coll.MaxCornerY || ColliderA->Coll.MinCornerY <= ColliderB->Coll.MaxCornerY && ColliderB->Coll.MaxCornerY <= ColliderA->Coll.MaxCornerY){
			
			//check for overlap on Z axis
			if(ColliderB->Coll.MinCornerZ <= ColliderA->Coll.MaxCornerZ && ColliderA->Coll.MaxCornerZ <= ColliderB->Coll.MaxCornerZ || ColliderA->Coll.MinCornerZ <= ColliderB->Coll.MaxCornerZ && ColliderB->Coll.MaxCornerZ <= ColliderA->Coll.MaxCornerZ){
				return true;
			}
			else{return false;}
		}
		else{return false;}
	}
	else{
		return false;
	}
}




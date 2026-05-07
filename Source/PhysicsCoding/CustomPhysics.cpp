// Fill out your copyright notice in the Description page of Project Settings.


#include "CustomPhysics.h"

// Sets default values for this component's properties
UCustomPhysics::UCustomPhysics()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	
	// ...
}

// Called when the game starts
void UCustomPhysics::BeginPlay()
{
	Super::BeginPlay();
	ParentObject = GetOwner();
	Position = ParentObject->GetActorLocation();
}


// Called every frame
void UCustomPhysics::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (bChangedBoxColor)
	{
		BoxColorTimer -= DeltaTime;
		if (BoxColorTimer <= 0){ChangeBoxColor(false);}
	}
	DrawCollisionBox();
	PhysicsUpdate(DeltaTime);
	// ...
}

//set up the collider bounding box information
void UCustomPhysics::InitializeBoundingBox(const float scale){
	Coll.InitializeBoundingBox(scale);
	StartScale = scale; //allow physics component to know object scale
}

//draws a debug box for visualizing collisions
void UCustomPhysics::DrawCollisionBox()
{
	DrawDebugBox(GetWorld(),Position, Coll.HalfVec, BoxColor, false, -1, -1, 1);
}

//Updates velocity, position and gravity each tick
void UCustomPhysics::PhysicsUpdate(float DeltaTime){
	
	//if not moving AND there's no graviy, don't apply physicsUpdate
	if(!Moving && !bGravityOn){return;}

	if (!bConstantVelocity){Velocity *=  DecelRate;} //dampen velocity each tick unless set to constant
	
	//multiply velocity by acceleration
	if (Velocity.X > 0.1f){Velocity.X += Acceleration * DeltaTime;}
	if (Velocity.Y > 0.1f){Velocity.Y += Acceleration * DeltaTime;}
	if (Velocity.Z > 0.1f){Velocity.Z += Acceleration * DeltaTime;}
	
	LimitVelocity(); //cap velocity if it goes over limits
	
	//handle gravity
	if(bGravityOn){

		GravityVelocity += Gravity * DeltaTime;
		if(GravityVelocity > TerminalVelocity){GravityVelocity = TerminalVelocity;}
		Velocity.Z += -GravityVelocity * DeltaTime;
	}
	Position += Velocity * DeltaTime;
	bool moved = ParentObject->SetActorLocation(Position);
	
	Coll.UpdateBoundingBox(Position);
	
	if(Velocity.Size() <= MinVelocity){
		ResetVelocityAxis(true, true, true);
	}
}

//apply a random vertical velocity force
void UCustomPhysics::ApplyUpwardForce(){
	Moving = true;
	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Blue, TEXT("Applied upward force to object!"));
	float UpwardForce = FMath::RandRange(0.0f, MaxVelocityZ);
	Velocity.Z += UpwardForce; 
}

//apply a random horizontal velocity force
void UCustomPhysics::ApplyHorizontalForce(){
	Moving = true;
	float XForce = FMath::RandRange(-MaxVelocityX, MaxVelocityX);
	float YForce = FMath::RandRange(-MaxVelocityY, MaxVelocityY);
	Velocity.X += XForce;
	Velocity.Y += YForce;
	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Blue, TEXT("Applied horizontal force to object!"));
}

//directly change object position without adding to velocity (teleporting)
void UCustomPhysics::MoveObject(float MoveAmountX, float MoveAmountY, float MoveAmountZ){
	Position.X += MoveAmountX;
	Position.Y += MoveAmountY;
	Position.Z += MoveAmountZ;
	bool Moved = ParentObject->SetActorLocation(Position);
	Coll.UpdateBoundingBox(Position);
}

//set velocity to zero for the specified direction axes
void UCustomPhysics::ResetVelocityAxis(bool ResetX, bool ResetY, bool ResetZ){
	if(ResetX){Velocity.X = 0;}
	if(ResetY){Velocity.Y = 0;}
	if(ResetZ){Velocity.Z = 0;}
}

//Add a specified amount to velocity
void UCustomPhysics::AddVelocity(float NewVelocityX, float NewVelocityY, float NewVelocityZ){
	Moving = true;
	Velocity.X += NewVelocityX;
	Velocity.Y += NewVelocityY;
	Velocity.Z += NewVelocityZ;
}

//limits velocity to its maximum value
void UCustomPhysics::LimitVelocity()
{
	//doesn't cap Z velocity, which is handled by gravity,terminal velocity in physicsUpdate
	if(Velocity.X > MaxVelocityX){Velocity.X = MaxVelocityX;}
	if (Velocity.Y > MaxVelocityY){Velocity.Y = MaxVelocityY;}
}

//Sets the box color when colliding or when done colliding
void UCustomPhysics::ChangeBoxColor(bool SetCollidedColor)
{
	//set box color to red for collision
	if (SetCollidedColor)
	{
		BoxColor = FColor::Red;
		BoxColorTimer = MaxBoxColorTimer;
		bChangedBoxColor = true;
	}
	//reset box color to blue after collision timeout
	else
	{
		BoxColor = FColor::Blue;
		BoxColorTimer = 0.0f;
		bChangedBoxColor = false;
	}
}



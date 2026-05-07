// Fill out your copyright notice in the Description page of Project Settings.


#include "ColiderInfo.h"

//set up the collision bounding box
void FColliderInfo::InitializeBoundingBox(float StartScale)
{
    Width *= StartScale;
    Depth *= StartScale;
    Height *= StartScale;

    HalfVec.X = Width / 2.0f;
    HalfVec.Y = Depth / 2.0f;
    HalfVec.Z = Height / 2.0f;
}

//update each corner position of the collision bounding box
void FColliderInfo::UpdateBoundingBox(FVector Position)
{
    MinCornerX = Position.X -HalfVec.X;
    MaxCornerX = Position.X + HalfVec.X;
    MinCornerY = Position.Y - HalfVec.Y;
    MaxCornerY = Position.Y + HalfVec.Y;
    MinCornerZ = Position.Z - HalfVec.Z;
    MaxCornerZ = Position.Z + HalfVec.Z;
}
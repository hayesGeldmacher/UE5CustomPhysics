// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ColiderInfo.generated.h"

USTRUCT(BlueprintType)
struct FColliderInfo
{
    GENERATED_BODY()

    public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Width = 100.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Height = 100.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Depth = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FVector HalfVec = FVector(50.0f, 50.0f, 50.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float MinCornerX = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float MaxCornerX = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float MinCornerY = 0.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float MaxCornerY = 0.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float MinCornerZ = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float MaxCornerZ = 0.0;
    
public:
    void InitializeBoundingBox(float StartScale);
    
    void UpdateBoundingBox(FVector Position);
};

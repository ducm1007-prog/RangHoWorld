#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RangHoWorldTerrain.generated.h"

class USceneComponent;
class UPrimitiveComponent;
class UProceduralMeshComponent;
class UMaterialInterface;
class UPhysicalMaterial;

UCLASS()
class RANGHOWORLD_API ARangHoWorldTerrain : public AActor
{
    GENERATED_BODY()

public:
    ARangHoWorldTerrain();

protected:
    virtual void OnConstruction(const FTransform& Transform) override;

    UPROPERTY(VisibleAnywhere, Category="Terrain")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, Category="Terrain")
    TObjectPtr<UProceduralMeshComponent> DeltaGround;

    UPROPERTY(VisibleAnywhere, Category="Terrain")
    TObjectPtr<UProceduralMeshComponent> MainRoad;

    UPROPERTY(EditAnywhere, Category="Terrain|Materials")
    TObjectPtr<UMaterialInterface> GroundPBR;

    UPROPERTY(EditAnywhere, Category="Terrain|Materials")
    TObjectPtr<UMaterialInterface> AsphaltPBR;

    UPROPERTY(EditAnywhere, Category="Terrain|Shape", meta=(ClampMin="16", ClampMax="256"))
    int32 GridResolution = 120;

    UPROPERTY(EditAnywhere, Category="Terrain|Shape", meta=(ClampMin="5000.0"))
    float WorldWidth = 14000.0f;

    UPROPERTY(EditAnywhere, Category="Terrain|Shape", meta=(ClampMin="5000.0"))
    float WorldDepth = 10000.0f;

    UPROPERTY(EditAnywhere, Category="Terrain|Shape")
    float HeightAmplitude = 85.0f;

private:
    void BuildTerrain();
    float SampleHeight(float X, float Y) const;
    void BuildRoad();
    void ApplySurfacePhysics(UPrimitiveComponent* Component, float Friction, float Restitution);
    TObjectPtr<UPhysicalMaterial> GroundPhysics;
    TObjectPtr<UPhysicalMaterial> AsphaltPhysics;
};

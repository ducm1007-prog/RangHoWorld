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

    UFUNCTION(BlueprintCallable, Category="RangHoWorld|Weather")
    void SetRainIntensity(float Intensity);

    UFUNCTION(BlueprintPure, Category="RangHoWorld|Terrain")
    float GetRainIntensity() const { return RainIntensity; }

protected:
    virtual void OnConstruction(const FTransform& Transform) override;

    UPROPERTY(VisibleAnywhere, Category="Terrain")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, Category="Terrain")
    TObjectPtr<UProceduralMeshComponent> DeltaGround;

    UPROPERTY(VisibleAnywhere, Category="Terrain")
    TObjectPtr<UProceduralMeshComponent> MainRoad;

    UPROPERTY(VisibleAnywhere, Category="Terrain")
    TObjectPtr<UProceduralMeshComponent> LeftSidewalk;

    UPROPERTY(VisibleAnywhere, Category="Terrain")
    TObjectPtr<UProceduralMeshComponent> RightSidewalk;

    UPROPERTY(EditAnywhere, Category="Terrain|Materials")
    TObjectPtr<UMaterialInterface> GroundPBR;

    UPROPERTY(EditAnywhere, Category="Terrain|Materials")
    TObjectPtr<UMaterialInterface> AsphaltPBR;

    UPROPERTY(EditAnywhere, Category="Terrain|Materials")
    TObjectPtr<UMaterialInterface> SidewalkPBR;

    UPROPERTY(EditAnywhere, Category="Terrain|Shape", meta=(ClampMin="16", ClampMax="1024"))
    int32 GridResolution = 512;

    UPROPERTY(EditAnywhere, Category="Terrain|Shape", meta=(ClampMin="5000.0"))
    float WorldWidth = 1400000.0f;

    UPROPERTY(EditAnywhere, Category="Terrain|Shape", meta=(ClampMin="5000.0"))
    float WorldDepth = 1000000.0f;

    UPROPERTY(EditAnywhere, Category="Terrain|Shape", meta=(ClampMin="1.0", ClampMax="250.0"))
    float HeightAmplitude = 85.0f;

    UPROPERTY(EditAnywhere, Category="Terrain|Physics", meta=(ClampMin="0.1", ClampMax="2.0"))
    float DrySoilFriction = 0.82f;

    UPROPERTY(EditAnywhere, Category="Terrain|Physics", meta=(ClampMin="0.1", ClampMax="2.0"))
    float WetSoilFriction = 0.48f;

    UPROPERTY(EditAnywhere, Category="Terrain|Physics", meta=(ClampMin="0.1", ClampMax="2.0"))
    float DryAsphaltFriction = 0.92f;

    UPROPERTY(EditAnywhere, Category="Terrain|Physics", meta=(ClampMin="0.1", ClampMax="2.0"))
    float WetAsphaltFriction = 0.56f;

private:
    void BuildTerrain();
    float SampleHeight(float X, float Y) const;
    void BuildRoad();
    void BuildSidewalk(UProceduralMeshComponent* Mesh, float CenterY);
    void UpdateSurfacePhysics();
    void ApplySurfacePhysics(UPrimitiveComponent* Component, float Friction, float Restitution);

    UPROPERTY(Transient)
    TObjectPtr<UPhysicalMaterial> GroundPhysics;

    UPROPERTY(Transient)
    TObjectPtr<UPhysicalMaterial> AsphaltPhysics;

    UPROPERTY(Transient)
    TObjectPtr<UPhysicalMaterial> SidewalkPhysics;

    UPROPERTY(VisibleInstanceOnly, Category="Terrain|Weather")
    float RainIntensity = 0.0f;
};

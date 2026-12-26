#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RangHoWorldTown.generated.h"

class UStaticMesh;
class UMaterialInterface;
class UPointLightComponent;

UCLASS()
class RANGHOWORLD_API ARangHoWorldTown : public AActor
{
    GENERATED_BODY()

public:
    ARangHoWorldTown();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

protected:
    virtual void OnConstruction(const FTransform& Transform) override;

    UPROPERTY(EditAnywhere, Category="Town")
    TObjectPtr<UStaticMesh> CubeMesh;

    // Assign the imported Content/Art/Buildings/SaigonTubeHouse_A.obj asset here
    // in the Unreal Editor to use the authored facade mesh instead of blockout parts.
    UPROPERTY(EditAnywhere, Category="Town|Production Meshes")
    TObjectPtr<UStaticMesh> SaigonTubeHouseMesh;

    // Assign production-quality modular assets in the Unreal Editor.
    UPROPERTY(EditAnywhere, Category="Town|Production Meshes")
    TObjectPtr<UStaticMesh> SaigonTowerMesh;

    UPROPERTY(EditAnywhere, Category="Town|Production Meshes")
    TObjectPtr<UStaticMesh> CholonShopMesh;

    UPROPERTY(EditAnywhere, Category="Town|Production Meshes")
    TObjectPtr<UStaticMesh> StreetTreeMesh;

    // Assign the imported original patrol-car Static Mesh to replace the blockout vehicle.
    UPROPERTY(EditAnywhere, Category="Town|Production Meshes")
    TObjectPtr<UStaticMesh> PoliceVehicleMesh;

    UPROPERTY(EditAnywhere, Category="Town|PBR Surfaces")
    TObjectPtr<UMaterialInterface> BuildingMaterial;

    UPROPERTY(EditAnywhere, Category="Town|PBR Surfaces")
    TObjectPtr<UMaterialInterface> GroundMaterial;

    UPROPERTY(EditAnywhere, Category="Town|PBR Surfaces")
    TObjectPtr<UMaterialInterface> AsphaltMaterial;

    UPROPERTY(EditAnywhere, Category="Town|PBR Surfaces")
    TObjectPtr<UMaterialInterface> SidewalkMaterial;

    UPROPERTY(EditAnywhere, Category="Town|PBR Surfaces")
    TObjectPtr<UMaterialInterface> WetMudMaterial;

    UPROPERTY(EditAnywhere, Category="Town")
    int32 HouseRows = 4;

    UPROPERTY(EditAnywhere, Category="Town")
    int32 HousesPerRow = 8;

private:
    void BuildTown();
    void UpdateNightLights();
    float DayClockHours = 6.0f;
    float DayLengthMinutes = 24.0f;
    float PoliceFlashTimer = 0.0f;
    bool bNightLightsOn = false;
    bool bPoliceRedPhase = false;

    UPROPERTY(Transient)
    TArray<TObjectPtr<UPointLightComponent>> StreetLights;

    UPROPERTY(Transient)
    TArray<TObjectPtr<UPointLightComponent>> PoliceFlashers;
    UPROPERTY()
    TObjectPtr<UStaticMesh> TreeTrunkFallbackMesh;

    UPROPERTY()
    TObjectPtr<UStaticMesh> TreeCanopyFallbackMesh;

    UStaticMeshComponent* AddAuthoredMesh(FName Name, UStaticMesh* Mesh, FVector Location, FVector Scale, bool bCollision = true);
    UStaticMeshComponent* AddBlock(FName Name, FVector Location, FVector Scale, FLinearColor Tint, bool bCollision = true, UMaterialInterface* SurfaceMaterial = nullptr);
};
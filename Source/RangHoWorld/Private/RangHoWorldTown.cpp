#include "RangHoWorldTown.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SpotLightComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

ARangHoWorldTown::ARangHoWorldTown()
{
    PrimaryActorTick.bCanEverTick = true;
    USceneComponent* SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("TownRoot"));
    RootComponent = SceneRoot;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded()) CubeMesh = Cube.Object;

    static ConstructorHelpers::FObjectFinder<UMaterialInterface> BasicMat(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    if (BasicMat.Succeeded()) BuildingMaterial = BasicMat.Object;
}

void ARangHoWorldTown::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    BuildTown();
}

UStaticMeshComponent* ARangHoWorldTown::AddBlock(FName Name, FVector Location, FVector Scale, FLinearColor Tint, bool bCollision, UMaterialInterface* SurfaceMaterial)
{
    UStaticMeshComponent* Part = NewObject<UStaticMeshComponent>(this, Name);
    Part->SetupAttachment(RootComponent);
    Part->SetStaticMesh(CubeMesh);
    Part->SetRelativeLocation(Location);
    Part->SetRelativeScale3D(Scale);
    Part->SetMobility(EComponentMobility::Static);
    Part->SetCastShadow(true);
    Part->bCastDynamicShadow = true;
    Part->bAffectDynamicIndirectLighting = true;
    Part->bReceivesDecals = true;
    Part->SetCollisionEnabled(bCollision ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
    Part->SetCollisionObjectType(ECC_WorldStatic);
    Part->SetCollisionResponseToAllChannels(ECR_Block);
    UMaterialInterface* ChosenMaterial = SurfaceMaterial ? SurfaceMaterial : BuildingMaterial;
    if (ChosenMaterial)
    {
        UMaterialInstanceDynamic* MI = UMaterialInstanceDynamic::Create(ChosenMaterial, this);
        MI->SetVectorParameterValue(TEXT("Color"), Tint);
        MI->SetVectorParameterValue(TEXT("BaseColor"), Tint);
        Part->SetMaterial(0, MI);
    }
    Part->RegisterComponent();
    return Part;
}

void ARangHoWorldTown::BuildTown()
{
    if (!CubeMesh) return;

    // Clear generated construction components before rebuilding in the editor.
    TArray<UPointLightComponent*> ExistingLights;
    GetComponents<UPointLightComponent>(ExistingLights);
    for (UPointLightComponent* Light : ExistingLights)
        if (Light) Light->DestroyComponent();
    StreetLights.Reset();
    PoliceFlashers.Reset();
    TArray<UStaticMeshComponent*> Existing;
    GetComponents<UStaticMeshComponent>(Existing);
    for (UStaticMeshComponent* Part : Existing)
        if (Part) Part->DestroyComponent();

    // Flat coastal delta ground, paved arterial roads, side streets and canal.
    AddBlock(TEXT("MarketStreet"), FVector(-1800,0,8), FVector(18,520,0.12f), FLinearColor::White, true, AsphaltMaterial);
    AddBlock(TEXT("CanalWater"), FVector(0,3650,-18), FVector(720,82,0.12f), FLinearColor(0.035f,0.19f,0.24f), false);
    AddBlock(TEXT("RiverPromenade"), FVector(0,3450,15), FVector(720,12,0.18f), FLinearColor::White, true, SidewalkMaterial);
    AddBlock(TEXT("BridgeDeck"), FVector(0,3650,45), FVector(95,14,0.65f), FLinearColor(0.28f,0.29f,0.29f));

    const FLinearColor WallA(0.72f,0.66f,0.53f);
    const FLinearColor WallB(0.58f,0.65f,0.62f);
    const FLinearColor WallC(0.73f,0.72f,0.64f);
    const FLinearColor Roof(0.16f,0.19f,0.20f);
    const FLinearColor Glass(0.055f,0.15f,0.19f);
    const FLinearColor Door(0.22f,0.13f,0.075f);

    // Narrow Vietnamese tube houses and shop-houses in compact street blocks.
    for (int32 Row=0; Row<HouseRows; ++Row)
    {
        for (int32 I=0; I<HousesPerRow; ++I)
        {
            const float X = -5600.0f + I*1450.0f;
            const float Y = (Row<2 ? -1850.0f : 1850.0f) + (Row%2)*420.0f;
            const float H = (I%3==0) ? 720.0f : 560.0f;
            const FLinearColor Wall = (I%3==0) ? WallA : ((I%3==1) ? WallB : WallC);
            const FName Prefix(*FString::Printf(TEXT("TubeHouse_%02d_%02d"),Row,I));

            AddBlock(FName(* (Prefix.ToString()+TEXT("_Body"))), FVector(X,Y,H*0.5f+15), FVector(5.7f,3.6f,H/100.0f), Wall);
            AddBlock(FName(*(Prefix.ToString()+TEXT("_FlatRoof"))), FVector(X,Y,H+35), FVector(6.0f,3.9f,0.22f), Roof);
            AddBlock(FName(*(Prefix.ToString()+TEXT("_Door"))), FVector(X-170,Y-184,115), FVector(0.72f,0.12f,2.25f), Door);
            AddBlock(FName(*(Prefix.ToString()+TEXT("_WindowLeft"))), FVector(X+105,Y-187,310), FVector(1.35f,0.10f,1.25f), Glass, false);
            AddBlock(FName(*(Prefix.ToString()+TEXT("_WindowUpper"))), FVector(X+115,Y-187,H-150), FVector(1.35f,0.10f,1.05f), Glass, false);
            AddBlock(FName(*(Prefix.ToString()+TEXT("_Awning"))), FVector(X,Y-245,255), FVector(5.9f,1.2f,0.12f), FLinearColor(0.60f,0.18f,0.10f), false);
            // Roof water tank and rooftop utility detail common on coastal town buildings.
            if (I%2==0)
                AddBlock(FName(*(Prefix.ToString()+TEXT("_WaterTank"))), FVector(X+170,Y+60,H+100), FVector(0.85f,0.85f,0.75f), FLinearColor(0.22f,0.29f,0.31f));
        }
    }

    // Market hall, seafood stalls, fishing piers and simple waterfront sheds.
    AddBlock(TEXT("MarketHall"), FVector(-1800,-900,240), FVector(10,8,4.8f), FLinearColor(0.64f,0.57f,0.43f));
    AddBlock(TEXT("MarketRoof"), FVector(-1800,-900,500), FVector(10.8f,8.8f,0.38f), Roof);
    for (int32 Stall=0; Stall<6; ++Stall)
    {
        const float X=-2450.0f+Stall*260.0f;
        AddBlock(FName(*FString::Printf(TEXT("SeafoodStall_%d"),Stall)),FVector(X,-1200,95),FVector(1.0f,1.1f,1.9f),FLinearColor(0.58f,0.39f,0.23f));
        AddBlock(FName(*FString::Printf(TEXT("StallCanopy_%d"),Stall)),FVector(X,-1200,210),FVector(1.3f,1.4f,0.12f),FLinearColor(0.72f,0.22f,0.10f),false);
    }
    for (int32 Pier=0; Pier<4; ++Pier)
    {
        const float X=-3000.0f+Pier*1900.0f;
        AddBlock(FName(*FString::Printf(TEXT("FishingPier_%d"),Pier)),FVector(X,3300,20),FVector(2.4f,10.0f,0.25f),FLinearColor(0.30f,0.20f,0.12f));
        for (int32 Post=0; Post<5; ++Post)
            AddBlock(FName(*FString::Printf(TEXT("PierPost_%d_%d"),Pier,Post)),FVector(X-180+Post*90,3300,100),FVector(0.16f,0.16f,1.8f),FLinearColor(0.20f,0.15f,0.10f));
    }

    // Roadside palms, utility poles and streetlights to establish the coastal streetscape.
    for (int32 I=0; I<18; ++I)
    {
        const float X=-6200.0f+I*720.0f;
        AddBlock(FName(*FString::Printf(TEXT("PalmTrunk_%d"),I)),FVector(X,520,210),FVector(0.30f,0.30f,4.2f),FLinearColor(0.28f,0.18f,0.09f));
        AddBlock(FName(*FString::Printf(TEXT("PalmCrown_%d"),I)),FVector(X,520,455),FVector(1.8f,1.8f,0.42f),FLinearColor(0.10f,0.24f,0.10f),false);
        AddBlock(FName(*FString::Printf(TEXT("PowerPole_%d"),I)),FVector(X, -420,340),FVector(0.12f,0.12f,6.8f),FLinearColor(0.20f,0.19f,0.16f));
    }
\n
    // Warm street lighting with movable shadow-casting fixtures.
    for (int32 I=0; I<14; ++I)
    {
        const float X=-6300.0f+I*950.0f;
        const float Y=(I%2==0) ? -650.0f : 650.0f;
        const float ArmSide=(Y<0.0f)?1.0f:-1.0f;
        AddBlock(FName(*FString::Printf(TEXT("LampPole_%02d"),I)),
            FVector(X,Y,390.0f),FVector(0.11f,0.11f,7.8f),FLinearColor(0.14f,0.15f,0.16f));
        AddBlock(FName(*FString::Printf(TEXT("LampArm_%02d"),I)),
            FVector(X,Y+ArmSide*105.0f,775.0f),FVector(0.12f,1.35f,0.12f),FLinearColor(0.14f,0.15f,0.16f));
        UPointLightComponent* Lamp=NewObject<UPointLightComponent>(this,FName(*FString::Printf(TEXT("LampLight_%02d"),I)));
        Lamp->SetupAttachment(RootComponent);
        Lamp->SetRelativeLocation(FVector(X,Y+ArmSide*190.0f,735.0f));
        Lamp->SetMobility(EComponentMobility::Movable);
        Lamp->SetIntensity(5200.0f);
        Lamp->SetAttenuationRadius(1850.0f);
        Lamp->SetLightColor(FLinearColor(1.0f,0.78f,0.52f));
        Lamp->SetCastShadows(true);
        Lamp->SetCastVolumetricShadow(true);
        Lamp->RegisterComponent();
        StreetLights.Add(Lamp);
    }

    // Police checkpoint and marked patrol-car blockout; replace with final licensed assets.
    AddBlock(TEXT("PoliceCheckpoint"),FVector(3900.0f,-1050.0f,180.0f),
        FVector(8.0f,5.0f,3.6f),FLinearColor(0.78f,0.80f,0.82f));
    AddBlock(TEXT("PoliceBlueBand"),FVector(3900.0f,-1310.0f,190.0f),
        FVector(7.8f,0.12f,0.48f),FLinearColor(0.03f,0.12f,0.42f),false);
    AddBlock(TEXT("PoliceSign"),FVector(3900.0f,-1320.0f,330.0f),
        FVector(3.2f,0.10f,0.55f),FLinearColor(0.04f,0.12f,0.28f),false);
    const FVector Patrol(3300.0f,-720.0f,65.0f);
    AddBlock(TEXT("PolicePatrolBody"),Patrol,FVector(4.6f,2.0f,0.72f),FLinearColor(0.82f,0.84f,0.86f));
    AddBlock(TEXT("PolicePatrolHood"),Patrol+FVector(145.0f,0.0f,42.0f),
        FVector(1.55f,1.95f,0.22f),FLinearColor(0.03f,0.12f,0.34f));
    AddBlock(TEXT("PolicePatrolCabin"),Patrol+FVector(-25.0f,0.0f,78.0f),
        FVector(2.05f,1.65f,0.72f),FLinearColor(0.82f,0.84f,0.86f));
    AddBlock(TEXT("PoliceLightBar"),Patrol+FVector(-10.0f,0.0f,125.0f),
        FVector(0.72f,0.34f,0.12f),FLinearColor(0.04f,0.12f,0.85f),false);

    // Four dark wheels and front/rear bumpers make the patrol-car blockout readable.
    for (int32 Wheel=0; Wheel<4; ++Wheel)
    {
        const float WheelX = (Wheel<2) ? -125.0f : 135.0f;
        const float WheelY = (Wheel%2==0) ? -105.0f : 105.0f;
        AddBlock(FName(*FString::Printf(TEXT("PoliceWheel_%d"),Wheel)),
            Patrol+FVector(WheelX,WheelY,-12.0f),FVector(0.48f,0.20f,0.48f),
            FLinearColor(0.025f,0.028f,0.03f),true);
    }
    AddBlock(TEXT("PoliceFrontBumper"),Patrol+FVector(245.0f,0.0f,-8.0f),
        FVector(0.18f,2.05f,0.18f),FLinearColor(0.12f,0.13f,0.14f));
    AddBlock(TEXT("PoliceRearBumper"),Patrol+FVector(-245.0f,0.0f,-8.0f),
        FVector(0.18f,2.05f,0.18f),FLinearColor(0.12f,0.13f,0.14f));

    const auto AddFlasher = [this, &Patrol](FName Name, FVector Offset, FLinearColor Color)
    {
        UPointLightComponent* Flasher = NewObject<UPointLightComponent>(this,Name);
        Flasher->SetupAttachment(RootComponent);
        Flasher->SetRelativeLocation(Patrol+Offset);
        Flasher->SetMobility(EComponentMobility::Movable);
        Flasher->SetLightColor(Color);
        Flasher->SetIntensity(0.0f);
        Flasher->SetAttenuationRadius(1150.0f);
        Flasher->SetCastShadows(false);
        Flasher->RegisterComponent();
        PoliceFlashers.Add(Flasher);
    };
    AddFlasher(TEXT("PoliceRedFlasher"),FVector(-10.0f,-52.0f,145.0f),FLinearColor(1.0f,0.015f,0.01f));
    AddFlasher(TEXT("PoliceBlueFlasher"),FVector(-10.0f,52.0f,145.0f),FLinearColor(0.015f,0.12f,1.0f));
}

void ARangHoWorldTown::BeginPlay()
{
    Super::BeginPlay();
    DayClockHours = 6.0f;
    UpdateNightLights();
}

void ARangHoWorldTown::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    const float SafeDayLength = FMath::Max(1.0f,DayLengthMinutes);
    DayClockHours = FMath::Fmod(DayClockHours + (DeltaSeconds/(SafeDayLength*60.0f))*24.0f,24.0f);
    const bool bShouldBeNight = (DayClockHours >= 18.0f || DayClockHours < 6.0f);
    if (bShouldBeNight != bNightLightsOn)
        UpdateNightLights();

    PoliceFlashTimer += DeltaSeconds;
    if (PoliceFlashTimer >= 0.28f)
    {
        PoliceFlashTimer = 0.0f;
        const bool bRedPhase = (FMath::Fmod(DayClockHours*3600.0f + GetWorld()->GetTimeSeconds(),0.56f) < 0.28f);
        for (int32 Index=0; Index<PoliceFlashers.Num(); ++Index)
        {
            if (PoliceFlashers[Index])
                PoliceFlashers[Index]->SetIntensity((Index==0)==bRedPhase ? 18000.0f : 0.0f);
        }
    }
}

void ARangHoWorldTown::UpdateNightLights()
{
    bNightLightsOn = (DayClockHours >= 18.0f || DayClockHours < 6.0f);
    for (UPointLightComponent* Lamp : StreetLights)
        if (Lamp) Lamp->SetVisibility(bNightLightsOn);
}
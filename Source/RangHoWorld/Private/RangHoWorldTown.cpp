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
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if (Cylinder.Succeeded()) TreeTrunkFallbackMesh = Cylinder.Object;
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (Sphere.Succeeded()) TreeCanopyFallbackMesh = Sphere.Object;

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

UStaticMeshComponent* ARangHoWorldTown::AddAuthoredMesh(FName Name, UStaticMesh* Mesh, FVector Location, FVector Scale, bool bCollision)
{
    if (!Mesh) return nullptr;
    UStaticMeshComponent* Part = NewObject<UStaticMeshComponent>(this, Name);
    Part->SetupAttachment(RootComponent);
    Part->SetStaticMesh(Mesh);
    Part->SetRelativeLocation(Location);
    Part->SetRelativeScale3D(Scale);
    Part->SetMobility(EComponentMobility::Static);
    Part->SetCastShadow(true);
    Part->bCastDynamicShadow = true;
    Part->bReceivesDecals = true;
    Part->SetCollisionEnabled(bCollision ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
    Part->SetCollisionObjectType(ECC_WorldStatic);
    Part->SetCollisionResponseToAllChannels(ECR_Block);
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
    AddBlock(TEXT("MarketStreet"), FVector(-180000,0,8), FVector(18,520,0.12f), FLinearColor::White, true, AsphaltMaterial);
    AddBlock(TEXT("CanalWater"), FVector(0,365000,-18), FVector(720,82,0.12f), FLinearColor(0.035f,0.19f,0.24f), false);
    AddBlock(TEXT("RiverPromenade"), FVector(0,345000,15), FVector(720,12,0.18f), FLinearColor::White, true, SidewalkMaterial);
    AddBlock(TEXT("BridgeDeck"), FVector(0,365000,45), FVector(95,14,0.65f), FLinearColor(0.28f,0.29f,0.29f));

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

            // Prefer the authored architectural mesh when it has been imported and
            // assigned in the editor. The procedural facade below remains a fallback.
            if (SaigonTubeHouseMesh)
            {
                UStaticMeshComponent* AuthoredHouse = NewObject<UStaticMeshComponent>(this,Prefix);
                AuthoredHouse->SetupAttachment(RootComponent);
                AuthoredHouse->SetStaticMesh(SaigonTubeHouseMesh);
                AuthoredHouse->SetRelativeLocation(FVector(X,Y,0.0f));
                AuthoredHouse->SetRelativeScale3D(FVector(0.65f));
                AuthoredHouse->SetMobility(EComponentMobility::Static);
                AuthoredHouse->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
                AuthoredHouse->SetCollisionObjectType(ECC_WorldStatic);
                AuthoredHouse->SetCollisionResponseToAllChannels(ECR_Block);
                AuthoredHouse->SetCastShadow(true);
                AuthoredHouse->RegisterComponent();
                continue;
            }

            AddBlock(FName(* (Prefix.ToString()+TEXT("_Body"))), FVector(X,Y,H*0.5f+15), FVector(5.7f,3.6f,H/100.0f), Wall);
            AddBlock(FName(*(Prefix.ToString()+TEXT("_FlatRoof"))), FVector(X,Y,H+35), FVector(6.0f,3.9f,0.22f), Roof);
            AddBlock(FName(*(Prefix.ToString()+TEXT("_Door"))), FVector(X-170,Y-184,115), FVector(0.72f,0.12f,2.25f), Door);
            AddBlock(FName(*(Prefix.ToString()+TEXT("_WindowLeft"))), FVector(X+105,Y-187,310), FVector(1.35f,0.10f,1.25f), Glass, false);
            AddBlock(FName(*(Prefix.ToString()+TEXT("_WindowUpper"))), FVector(X+115,Y-187,H-150), FVector(1.35f,0.10f,1.05f), Glass, false);
            AddBlock(FName(*(Prefix.ToString()+TEXT("_Awning"))), FVector(X,Y-245,255), FVector(5.9f,1.2f,0.12f), FLinearColor(0.60f,0.18f,0.10f), false);

            // Facade detailing: recessed-looking window surrounds, sills, balcony,
            // parapet and visible split A/C units. These remain lightweight blockout
            // meshes until the production facade kit is imported.
            const FLinearColor Frame(0.78f,0.75f,0.66f);
            const FLinearColor Metal(0.16f,0.19f,0.20f);
            for (int32 Floor=0; Floor<2; ++Floor)
            {
                const float WindowZ = (Floor==0) ? 330.0f : H-155.0f;
                for (int32 Bay=0; Bay<2; ++Bay)
                {
                    const float WindowX = X + (Bay==0 ? -105.0f : 125.0f);
                    const FString Tag = Prefix.ToString()+FString::Printf(TEXT("_F%d_B%d"),Floor,Bay);
                    AddBlock(FName(*(Tag+TEXT("_Lintel"))),FVector(WindowX,Y-194,WindowZ+73),FVector(1.62f,0.13f,0.12f),Frame,false);
                    AddBlock(FName(*(Tag+TEXT("_Sill"))),FVector(WindowX,Y-194,WindowZ-73),FVector(1.62f,0.18f,0.12f),Frame,false);
                    AddBlock(FName(*(Tag+TEXT("_JambL"))),FVector(WindowX-78,Y-194,WindowZ),FVector(0.12f,0.13f,1.35f),Frame,false);
                    AddBlock(FName(*(Tag+TEXT("_JambR"))),FVector(WindowX+78,Y-194,WindowZ),FVector(0.12f,0.13f,1.35f),Frame,false);
                    AddBlock(FName(*(Tag+TEXT("_Mullion"))),FVector(WindowX,Y-198,WindowZ),FVector(0.045f,0.05f,1.22f),Metal,false);
                }
            }
            AddBlock(FName(*(Prefix.ToString()+TEXT("_BalconySlab"))),FVector(X,Y-255,430),FVector(5.35f,0.62f,0.12f),Frame,false);
            AddBlock(FName(*(Prefix.ToString()+TEXT("_BalconyRailTop"))),FVector(X,Y-286,490),FVector(5.25f,0.08f,0.07f),Metal,false);
            AddBlock(FName(*(Prefix.ToString()+TEXT("_BalconyRailBottom"))),FVector(X,Y-286,390),FVector(5.25f,0.08f,0.07f),Metal,false);
            for (int32 Rail=0; Rail<9; ++Rail)
                AddBlock(FName(*(Prefix.ToString()+FString::Printf(TEXT("_BalconyRail_%d"),Rail))),
                    FVector(X-260.0f+Rail*65.0f,Y-286,440),FVector(0.045f,0.07f,0.52f),Metal,false);
            AddBlock(FName(*(Prefix.ToString()+TEXT("_ACUnit"))),FVector(X+245,Y-208,250),FVector(0.62f,0.38f,0.42f),FLinearColor(0.68f,0.70f,0.69f),false);
            AddBlock(FName(*(Prefix.ToString()+TEXT("_ParapetFront"))),FVector(X,Y-180,H+68),FVector(5.9f,0.12f,0.38f),Frame,false);
            AddBlock(FName(*(Prefix.ToString()+TEXT("_ShopSign"))),FVector(X,Y-202,175),FVector(4.9f,0.12f,0.42f),
                (I%2==0)?FLinearColor(0.08f,0.22f,0.25f):FLinearColor(0.55f,0.12f,0.06f),false);

            // Roof water tank and rooftop utility detail common on coastal town buildings.
            if (I%2==0)
                AddBlock(FName(*(Prefix.ToString()+TEXT("_WaterTank"))), FVector(X+170,Y+60,H+100), FVector(0.85f,0.85f,0.75f), FLinearColor(0.22f,0.29f,0.31f));
        }
    }

    // SAIGON WORLD BLOCKOUT: 14 x 10 km planning footprint.
    // These are district silhouettes only; production meshes/materials are still required.
    const FLinearColor Concrete(0.43f,0.46f,0.47f);
    const FLinearColor TowerGlass(0.045f,0.13f,0.19f);
    const FLinearColor WarmFacade(0.68f,0.52f,0.37f);
    const FLinearColor Green(0.08f,0.22f,0.10f);

    // Connected boulevard grid.
    for (int32 Road=0; Road<7; ++Road)
    {
        const float Y=-3900.0f+Road*1250.0f;
        AddBlock(FName(*FString::Printf(TEXT("SaigonBoulevard_%02d"),Road)),
            FVector(0.0f,Y*100.0f,12.0f),FVector(14000.0f,14.0f,0.16f),
            FLinearColor(0.105f,0.115f,0.12f),false,AsphaltMaterial);
    }
    for (int32 Road=0; Road<9; ++Road)
    {
        const float X=-6000.0f+Road*1450.0f;
        AddBlock(FName(*FString::Printf(TEXT("SaigonCrossStreet_%02d"),Road)),
            FVector(X*100.0f,0.0f,13.0f),FVector(12.0f,10000.0f,0.16f),
            FLinearColor(0.11f,0.12f,0.125f),false,AsphaltMaterial);
    }

    // Downtown skyline with varied tower heights and facade bands.
    for (int32 Tower=0; Tower<15; ++Tower)
    {
        const int32 Col=Tower%5, Row=Tower/5;
        const float X=-1050.0f+Col*520.0f, Y=-1150.0f+Row*620.0f;
        const float H=10500.0f+(Tower%4)*3900.0f;
        if (SaigonTowerMesh)
        {
            AddAuthoredMesh(FName(*FString::Printf(TEXT("DowntownTower_%02d_Authored"),Tower)),
                SaigonTowerMesh,FVector(X*100.0f,Y*100.0f,0.0f),
                FVector(1.0f,1.0f,H/12200.0f),true);
        }
        else
        {
            AddBlock(FName(*FString::Printf(TEXT("DowntownTower_%02d_Core"),Tower)),
                FVector(X*100.0f,Y*100.0f,H*0.5f),FVector(2.0f+(Tower%2)*0.35f,1.8f+(Tower%3)*0.2f,H/100.0f),
                (Tower%3==0)?TowerGlass:Concrete);
            AddBlock(FName(*FString::Printf(TEXT("DowntownTower_%02d_Crown"),Tower)),
                FVector(X,Y,H+18.0f),FVector(2.12f,1.92f,0.28f),
                (Tower%2==0)?WarmFacade:TowerGlass,false);
            for (int32 Floor=1; Floor<5; ++Floor)
                AddBlock(FName(*FString::Printf(TEXT("DowntownTower_%02d_Band_%02d"),Tower,Floor)),
                    FVector(X,Y,Floor*H/5.0f),FVector(2.04f,1.84f,0.045f),
                    FLinearColor(0.12f,0.20f,0.23f),false);
        }
    }

    // Landmark tower silhouette and riverside mixed-use neighborhood.
    AddBlock(TEXT("SaigonLandmarkPodium"),FVector(225000.0f,155000.0f,210.0f),
        FVector(8.0f,7.0f,4.2f),Concrete);
    AddBlock(TEXT("SaigonLandmarkTower"),FVector(225000.0f,155000.0f,9000.0f),
        FVector(2.5f,2.4f,160.0f),TowerGlass);
    AddBlock(TEXT("SaigonLandmarkCrown"),FVector(225000.0f,155000.0f,18100.0f),
        FVector(0.75f,0.75f,1.0f),WarmFacade,false);
    for (int32 Block=0; Block<8; ++Block)
    {
        const float X=2850.0f+(Block%4)*680.0f;
        const float Y=1050.0f+(Block/4)*720.0f;
        const float H=2800.0f+(Block%3)*950.0f;
        AddBlock(FName(*FString::Printf(TEXT("RiversideMixedUse_%02d"),Block)),
            FVector(X,Y,H*0.5f),FVector(4.8f,3.8f,H/100.0f),
            (Block%2==0)?WarmFacade:WallB);
    }

    // Cholon-inspired commercial quarter.
    for (int32 Shop=0; Shop<24; ++Shop)
    {
        const int32 Row=Shop/8, Col=Shop%8;
        const float X=-55500.0f+Col*850.0f, Y=24500.0f+Row*2200.0f;
        const float H=2600.0f+(Shop%4)*550.0f;
        if (CholonShopMesh)
        {
            AddAuthoredMesh(FName(*FString::Printf(TEXT("CholonShop_%02d_Authored"),Shop)),
                CholonShopMesh,FVector(X,Y,0.0f),
                FVector(1.0f,1.0f,H/1720.0f),true);
        }
        else
        {
            AddBlock(FName(*FString::Printf(TEXT("CholonShop_%02d"),Shop)),
                FVector(X,Y,H*0.5f),FVector(8.2f,18.0f,H/100.0f),
                (Shop%3==0)?WarmFacade:WallA);
            AddBlock(FName(*FString::Printf(TEXT("CholonAwning_%02d"),Shop)),
                FVector(X,Y-920.0f,145.0f),FVector(8.4f,1.1f,0.12f),
                (Shop%2==0)?FLinearColor(0.62f,0.12f,0.08f):FLinearColor(0.08f,0.24f,0.34f),false);
        }
    }

    // Thu Duc-inspired residential towers and green superblocks.
    for (int32 Block=0; Block<12; ++Block)
    {
        const int32 Col=Block%4, Row=Block/4;
        const float X=3000.0f+Col*720.0f, Y=-3300.0f+Row*820.0f;
        AddBlock(FName(*FString::Printf(TEXT("NewCityPodium_%02d"),Block)),
            FVector(X,Y,90.0f),FVector(5.8f,5.2f,1.8f),Concrete);
        for (int32 Tower=0; Tower<3; ++Tower)
        {
            const float H=5200.0f+(Tower%2)*1800.0f;
            AddBlock(FName(*FString::Printf(TEXT("NewCityTower_%02d_%02d"),Block,Tower)),
                FVector(X-170.0f+Tower*170.0f,Y,H*0.5f),
                FVector(1.15f,1.25f,H/100.0f),TowerGlass);
        }
        AddBlock(FName(*FString::Printf(TEXT("NewCityPark_%02d"),Block)),
            FVector((X+340.0f)*100.0f,(Y+280.0f)*100.0f,22.0f),FVector(2.4f,2.0f,0.18f),Green,false);
    }

    // Elevated expressway and additional river crossings.
    AddBlock(TEXT("SaigonElevatedExpressway"),FVector(-50000.0f,-270000.0f,185.0f),
        FVector(72.0f,5.0f,0.42f),FLinearColor(0.25f,0.27f,0.28f),true,AsphaltMaterial);
    for (int32 Pier=0; Pier<12; ++Pier)
        AddBlock(FName(*FString::Printf(TEXT("ExpresswayPier_%02d"),Pier)),
            FVector((-3800.0f+Pier*600.0f)*100.0f,-270000.0f,90.0f),
            FVector(0.55f,0.65f,1.8f),Concrete);
    AddBlock(TEXT("SaigonRiverBridgeWest"),FVector(-260000.0f,365000.0f,70.0f),
        FVector(4.5f,22.0f,0.65f),Concrete);
    AddBlock(TEXT("SaigonRiverBridgeEast"),FVector(250000.0f,365000.0f,82.0f),
        FVector(4.5f,22.0f,0.72f),Concrete);

    // Pocket parks and tree clusters.
    for (int32 Park=0; Park<10; ++Park)
    {
        const float X=-5200.0f+(Park%5)*2450.0f, Y=-900.0f+(Park/5)*1900.0f;
        AddBlock(FName(*FString::Printf(TEXT("SaigonPocketPark_%02d"),Park)),
            FVector(X*100.0f,Y*100.0f,18.0f),FVector(5.0f,3.6f,0.14f),Green,false);
        for (int32 Tree=0; Tree<4; ++Tree)
        {
            const float TX=X-260.0f+(Tree%2)*520.0f, TY=Y-170.0f+(Tree/2)*340.0f;
            if (StreetTreeMesh)
            {
                AddAuthoredMesh(FName(*FString::Printf(TEXT("ParkTree_%02d_%02d_Authored"),Park,Tree)),
                    StreetTreeMesh,FVector(TX*100.0f,TY*100.0f,0.0f),FVector(1.0f),false);
            }
            else
            {
                UStaticMeshComponent* Trunk=NewObject<UStaticMeshComponent>(this,FName(*FString::Printf(TEXT("ParkTreeTrunk_%02d_%02d"),Park,Tree)));
                if (TreeTrunkFallbackMesh)
                {
                    Trunk->SetupAttachment(RootComponent);
                    Trunk->SetStaticMesh(TreeTrunkFallbackMesh);
                    Trunk->SetRelativeLocation(FVector(TX*100.0f,TY*100.0f,115.0f));
                    Trunk->SetRelativeScale3D(FVector(0.22f,0.22f,1.55f));
                    Trunk->SetCollisionEnabled(ECollisionEnabled::NoCollision);
                    Trunk->RegisterComponent();
                }
                UStaticMeshComponent* Canopy=NewObject<UStaticMeshComponent>(this,FName(*FString::Printf(TEXT("ParkTreeCanopy_%02d_%02d"),Park,Tree)));
                if (TreeCanopyFallbackMesh)
                {
                    Canopy->SetupAttachment(RootComponent);
                    Canopy->SetStaticMesh(TreeCanopyFallbackMesh);
                    Canopy->SetRelativeLocation(FVector(TX*100.0f,TY*100.0f,330.0f));
                    Canopy->SetRelativeScale3D(FVector(1.15f,1.15f,1.35f));
                    Canopy->SetCollisionEnabled(ECollisionEnabled::NoCollision);
                    Canopy->RegisterComponent();
                }
            }
        }
    }

    // Market hall, seafood stalls, fishing piers and simple waterfront sheds.
    AddBlock(TEXT("MarketHall"), FVector(-180000,-90000,240), FVector(10,8,4.8f), FLinearColor(0.64f,0.57f,0.43f));
    AddBlock(TEXT("MarketRoof"), FVector(-180000,-90000,500), FVector(10.8f,8.8f,0.38f), Roof);
    for (int32 Stall=0; Stall<6; ++Stall)
    {
        const float X=(-2450.0f+Stall*260.0f)*100.0f;
        AddBlock(FName(*FString::Printf(TEXT("SeafoodStall_%d"),Stall)),FVector(X,-120000,95),FVector(1.0f,1.1f,1.9f),FLinearColor(0.58f,0.39f,0.23f));
        AddBlock(FName(*FString::Printf(TEXT("StallCanopy_%d"),Stall)),FVector(X,-120000,210),FVector(1.3f,1.4f,0.12f),FLinearColor(0.72f,0.22f,0.10f),false);
    }
    for (int32 Pier=0; Pier<4; ++Pier)
    {
        const float X=(-3000.0f+Pier*1900.0f)*100.0f;
        AddBlock(FName(*FString::Printf(TEXT("FishingPier_%d"),Pier)),FVector(X,330000,20),FVector(2.4f,10.0f,0.25f),FLinearColor(0.30f,0.20f,0.12f));
        for (int32 Post=0; Post<5; ++Post)
            AddBlock(FName(*FString::Printf(TEXT("PierPost_%d_%d"),Pier,Post)),FVector(X-180+Post*90,330000,100),FVector(0.16f,0.16f,1.8f),FLinearColor(0.20f,0.15f,0.10f));
    }

    // Roadside palms, utility poles and streetlights to establish the coastal streetscape.
    for (int32 I=0; I<18; ++I)
    {
        const float X=(-6200.0f+I*720.0f)*100.0f;
        AddBlock(FName(*FString::Printf(TEXT("PalmTrunk_%d"),I)),FVector(X,52000,210),FVector(0.30f,0.30f,4.2f),FLinearColor(0.28f,0.18f,0.09f));
        AddBlock(FName(*FString::Printf(TEXT("PalmCrown_%d"),I)),FVector(X,52000,455),FVector(1.8f,1.8f,0.42f),FLinearColor(0.10f,0.24f,0.10f),false);
        AddBlock(FName(*FString::Printf(TEXT("PowerPole_%d"),I)),FVector(X, -42000,340),FVector(0.12f,0.12f,6.8f),FLinearColor(0.20f,0.19f,0.16f));
    }


    // Warm street lighting with movable shadow-casting fixtures.
    for (int32 I=0; I<14; ++I)
    {
        const float X=(-6300.0f+I*950.0f)*100.0f;
        const float Y=((I%2==0) ? -650.0f : 650.0f)*100.0f;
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
    AddBlock(TEXT("PoliceCheckpoint"),FVector(390000.0f,-105000.0f,180.0f),
        FVector(8.0f,5.0f,3.6f),FLinearColor(0.78f,0.80f,0.82f));
    AddBlock(TEXT("PoliceBlueBand"),FVector(390000.0f,-131000.0f,190.0f),
        FVector(7.8f,0.12f,0.48f),FLinearColor(0.03f,0.12f,0.42f),false);
    AddBlock(TEXT("PoliceSign"),FVector(390000.0f,-132000.0f,330.0f),
        FVector(3.2f,0.10f,0.55f),FLinearColor(0.04f,0.12f,0.28f),false);
    const FVector Patrol(330000.0f,-72000.0f,65.0f);
    if (PoliceVehicleMesh)
    {
        // The authored source mesh is modelled at roughly 4.6 m x 1.9 m x 1.45 m.
        // Its origin is at ground centre; import at 1.0 scale and verify orientation.
        AddAuthoredMesh(TEXT("PolicePatrol_Authored"),PoliceVehicleMesh,Patrol,FVector(1.0f),true);
    }
    else
    {
        AddBlock(TEXT("PolicePatrolBody"),Patrol,FVector(4.6f,2.0f,0.72f),FLinearColor(0.82f,0.84f,0.86f));
        AddBlock(TEXT("PolicePatrolHood"),Patrol+FVector(145.0f,0.0f,42.0f),
            FVector(1.55f,1.95f,0.22f),FLinearColor(0.03f,0.12f,0.34f));
        AddBlock(TEXT("PolicePatrolCabin"),Patrol+FVector(-25.0f,0.0f,78.0f),
            FVector(2.05f,1.65f,0.72f),FLinearColor(0.82f,0.84f,0.86f));
        AddBlock(TEXT("PoliceLightBar"),Patrol+FVector(-10.0f,0.0f,125.0f),
            FVector(0.72f,0.34f,0.12f),FLinearColor(0.04f,0.12f,0.85f),false);

        // Four dark wheels and front/rear bumpers make the fallback patrol-car blockout readable.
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
    }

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
        bPoliceRedPhase = !bPoliceRedPhase;
        for (int32 Index=0; Index<PoliceFlashers.Num(); ++Index)
        {
            if (PoliceFlashers[Index])
                PoliceFlashers[Index]->SetIntensity((Index==0)==bPoliceRedPhase ? 18000.0f : 0.0f);
        }
    }
}

void ARangHoWorldTown::UpdateNightLights()
{
    bNightLightsOn = (DayClockHours >= 18.0f || DayClockHours < 6.0f);
    for (UPointLightComponent* Lamp : StreetLights)
        if (Lamp) Lamp->SetVisibility(bNightLightsOn);
}
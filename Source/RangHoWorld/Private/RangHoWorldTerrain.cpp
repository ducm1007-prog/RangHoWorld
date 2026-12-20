#include "RangHoWorldTerrain.h"
#include "ProceduralMeshComponent.h"
#include "PhysicsEngine/PhysicalMaterial.h"
#include "Components/SceneComponent.h"
#include "Materials/MaterialInterface.h"
#include "Materials/Material.h"
#include "Components/PrimitiveComponent.h"

ARangHoWorldTerrain::ARangHoWorldTerrain()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("TerrainRoot"));
    RootComponent = SceneRoot;

    DeltaGround = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("DeltaGround"));
    DeltaGround->SetupAttachment(SceneRoot);
    DeltaGround->SetMobility(EComponentMobility::Static);
    DeltaGround->bUseAsyncCooking = true;
    DeltaGround->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    DeltaGround->SetCollisionObjectType(ECC_WorldStatic);
    DeltaGround->SetCollisionResponseToAllChannels(ECR_Block);

    MainRoad = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("MainRoad"));
    MainRoad->SetupAttachment(SceneRoot);
    MainRoad->SetMobility(EComponentMobility::Static);
    MainRoad->bUseAsyncCooking = true;
    MainRoad->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    MainRoad->SetCollisionObjectType(ECC_WorldStatic);
    MainRoad->SetCollisionResponseToAllChannels(ECR_Block);
}

void ARangHoWorldTerrain::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    BuildTerrain();
    BuildRoad();
}

float ARangHoWorldTerrain::SampleHeight(float X, float Y) const
{
    // Low-relief Mekong-delta style ground: gentle natural undulation,
    // raised dry banks and a shallow depressed canal corridor.
    const float Broad = FMath::Sin(X * 0.00042f) * 17.0f
                      + FMath::Cos(Y * 0.00031f) * 13.0f
                      + FMath::Sin((X + Y) * 0.00019f) * 9.0f;
    const float Bank = 34.0f * FMath::Exp(-FMath::Square((Y - 3650.0f) / 520.0f));
    const float Canal = -58.0f * FMath::Exp(-FMath::Square((Y - 4050.0f) / 245.0f));
    const float Drainage = -12.0f * FMath::Exp(-FMath::Square((Y + 650.0f) / 150.0f));
    return Broad + Bank + Canal + Drainage;
}

void ARangHoWorldTerrain::BuildTerrain()
{
    if (!DeltaGround) return;
    const int32 N = FMath::Clamp(GridResolution, 16, 256);
    const float HalfW = WorldWidth * 0.5f;
    const float HalfD = WorldDepth * 0.5f;
    TArray<FVector> Vertices;
    TArray<int32> Triangles;
    TArray<FVector> Normals;
    TArray<FVector2D> UVs;
    TArray<FLinearColor> Colors;
    TArray<FProcMeshTangent> Tangents;
    Vertices.Reserve((N+1)*(N+1));
    UVs.Reserve((N+1)*(N+1));
    Colors.Reserve((N+1)*(N+1));

    for (int32 Y=0; Y<=N; ++Y)
    {
        for (int32 X=0; X<=N; ++X)
        {
            const float WX = -HalfW + WorldWidth * (float)X / N;
            const float WY = -HalfD + WorldDepth * (float)Y / N;
            const float Z = SampleHeight(WX, WY);
            Vertices.Add(FVector(WX, WY, Z));
            UVs.Add(FVector2D((float)X / N * 14.0f, (float)Y / N * 10.0f));

            const float Damp = FMath::Clamp(FMath::Exp(-FMath::Square((WY-4050.0f)/680.0f)),0.0f,1.0f);
            const float Grass = 0.35f + 0.25f * FMath::Sin(WX*0.0017f) * FMath::Cos(WY*0.0013f);
            Colors.Add(FLinearColor(Grass, 0.55f + Damp*0.2f, 0.28f + Damp*0.18f, Damp));
        }
    }

    for (int32 Y=0; Y<N; ++Y)
    {
        for (int32 X=0; X<N; ++X)
        {
            const int32 A = Y*(N+1)+X;
            const int32 B = A+1;
            const int32 C = A+(N+1);
            const int32 D = C+1;
            Triangles.Add(A); Triangles.Add(C); Triangles.Add(B);
            Triangles.Add(B); Triangles.Add(C); Triangles.Add(D);
        }
    }

    DeltaGround->ClearAllMeshSections();
    DeltaGround->CreateMeshSection_LinearColor(0, Vertices, Triangles, Normals, UVs, Colors, Tangents, true);
    if (GroundPBR) DeltaGround->SetMaterial(0, GroundPBR);
    else DeltaGround->SetMaterial(0, UMaterial::GetDefaultMaterial(MD_Surface));
    if (!GroundPhysics)
    {
        GroundPhysics = NewObject<UPhysicalMaterial>(this, TEXT("DeltaSoilPhysics"));
        GroundPhysics->Friction = 0.82f;
        GroundPhysics->Restitution = 0.02f;
        GroundPhysics->bOverrideFriction = true;
        GroundPhysics->bOverrideRestitution = true;
    }
    DeltaGround->SetPhysMaterialOverride(GroundPhysics);
}

void ARangHoWorldTerrain::BuildRoad()
{
    if (!MainRoad) return;
    const float HalfLength = WorldWidth * 0.5f;
    const float HalfRoad = 480.0f;
    TArray<FVector> V = {
        FVector(-HalfLength, -HalfRoad, SampleHeight(-HalfLength,-HalfRoad)+9),
        FVector( HalfLength, -HalfRoad, SampleHeight( HalfLength,-HalfRoad)+9),
        FVector(-HalfLength,  HalfRoad, SampleHeight(-HalfLength, HalfRoad)+9),
        FVector( HalfLength,  HalfRoad, SampleHeight( HalfLength, HalfRoad)+9)
    };
    TArray<int32> T = {0,2,1,1,2,3};
    TArray<FVector> N;
    TArray<FVector2D> U = {FVector2D(0,0),FVector2D(35,0),FVector2D(0,2),FVector2D(35,2)};
    TArray<FLinearColor> C = {FLinearColor::White,FLinearColor::White,FLinearColor::White,FLinearColor::White};
    TArray<FProcMeshTangent> Tan;
    MainRoad->ClearAllMeshSections();
    MainRoad->CreateMeshSection_LinearColor(0,V,T,N,U,C,Tan,true);
    if (AsphaltPBR) MainRoad->SetMaterial(0,AsphaltPBR);
    else MainRoad->SetMaterial(0,UMaterial::GetDefaultMaterial(MD_Surface));
    if (!AsphaltPhysics)
    {
        AsphaltPhysics = NewObject<UPhysicalMaterial>(this, TEXT("WetAsphaltPhysics"));
        AsphaltPhysics->Friction = 0.68f;
        AsphaltPhysics->Restitution = 0.01f;
        AsphaltPhysics->bOverrideFriction = true;
        AsphaltPhysics->bOverrideRestitution = true;
    }
    MainRoad->SetPhysMaterialOverride(AsphaltPhysics);
}

void ARangHoWorldTerrain::ApplySurfacePhysics(UPrimitiveComponent* Component, float Friction, float Restitution)
{
    if (!Component) return;
    UPhysicalMaterial* PM = NewObject<UPhysicalMaterial>(this);
    PM->Friction = Friction;
    PM->Restitution = Restitution;
    PM->bOverrideFriction = true;
    PM->bOverrideRestitution = true;
    Component->SetPhysMaterialOverride(PM);
}

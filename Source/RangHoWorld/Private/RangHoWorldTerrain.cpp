#include "RangHoWorldTerrain.h"
#include "ProceduralMeshComponent.h"
#include "PhysicsEngine/PhysicalMaterial.h"
#include "Components/SceneComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Materials/MaterialInterface.h"
#include "Materials/Material.h"

ARangHoWorldTerrain::ARangHoWorldTerrain()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("TerrainRoot"));
    RootComponent = SceneRoot;

    auto MakeMesh = [this](const TCHAR* Name)
    {
        UProceduralMeshComponent* Mesh = CreateDefaultSubobject<UProceduralMeshComponent>(Name);
        Mesh->SetupAttachment(SceneRoot);
        Mesh->SetMobility(EComponentMobility::Static);
        Mesh->bUseAsyncCooking = true;
        Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
        Mesh->SetCollisionObjectType(ECC_WorldStatic);
        Mesh->SetCollisionResponseToAllChannels(ECR_Block);
        return Mesh;
    };
    DeltaGround = MakeMesh(TEXT("DeltaGround"));
    MainRoad = MakeMesh(TEXT("MainRoad"));
    LeftSidewalk = MakeMesh(TEXT("LeftSidewalk"));
    RightSidewalk = MakeMesh(TEXT("RightSidewalk"));
}

void ARangHoWorldTerrain::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    BuildTerrain();
    BuildRoad();
    BuildSidewalk(LeftSidewalk, -1450.0f);
    BuildSidewalk(RightSidewalk, 1450.0f);
    UpdateSurfacePhysics();
}

float ARangHoWorldTerrain::SampleHeight(float X, float Y) const
{
    const float A = FMath::Clamp(HeightAmplitude, 1.0f, 250.0f);
    const float Broad = A * (0.20f * FMath::Sin(X * 0.00042f)
                           + 0.15f * FMath::Cos(Y * 0.00031f)
                           + 0.10f * FMath::Sin((X + Y) * 0.00019f));
    // A shallow drainage profile and raised river bank typical of a low coastal delta.
    const float Bank = 0.42f*A * FMath::Exp(-FMath::Square((Y - 365000.0f) / 52000.0f));
    const float Canal = -0.70f*A * FMath::Exp(-FMath::Square((Y - 365000.0f) / 24500.0f));
    const float Drainage = -0.16f*A * FMath::Exp(-FMath::Square((Y + 65000.0f) / 15000.0f));
    return Broad + Bank + Canal + Drainage;
}

void ARangHoWorldTerrain::BuildTerrain()
{
    if (!DeltaGround) return;
    const int32 N = FMath::Clamp(GridResolution, 16, 256);
    const float HalfW = WorldWidth * 0.5f;
    const float HalfD = WorldDepth * 0.5f;
    TArray<FVector> V;
    TArray<int32> I;
    TArray<FVector> Normals;
    TArray<FVector2D> UV;
    TArray<FLinearColor> Colors;
    TArray<FProcMeshTangent> Tangents;
    V.Reserve((N+1)*(N+1));
    UV.Reserve((N+1)*(N+1));
    Colors.Reserve((N+1)*(N+1));

    for (int32 Y=0; Y<=N; ++Y)
    {
        for (int32 X=0; X<=N; ++X)
        {
            const float WX = -HalfW + WorldWidth * (float)X / N;
            const float WY = -HalfD + WorldDepth * (float)Y / N;
            V.Add(FVector(WX, WY, SampleHeight(WX, WY)));
            UV.Add(FVector2D((float)X / N * 18.0f, (float)Y / N * 14.0f));
            const float WetZone = FMath::Exp(-FMath::Square((WY-365000.0f)/80000.0f));
            const float Variation = 0.5f + 0.5f*FMath::Sin(WX*0.0011f)*FMath::Cos(WY*0.0014f);
            Colors.Add(FLinearColor(0.30f+0.12f*Variation,0.34f+0.12f*Variation,0.20f+0.08f*Variation,WetZone));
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
            I.Add(A); I.Add(C); I.Add(B);
            I.Add(B); I.Add(C); I.Add(D);
        }
    }

    DeltaGround->ClearAllMeshSections();
    DeltaGround->CreateMeshSection_LinearColor(0,V,I,Normals,UV,Colors,Tangents,true);
    DeltaGround->SetMaterial(0,GroundPBR ? GroundPBR : UMaterial::GetDefaultMaterial(MD_Surface));
}

void ARangHoWorldTerrain::BuildRoad()
{
    if (!MainRoad) return;
    // Road follows the terrain profile instead of floating as a flat slab.
    const float HalfLength = WorldWidth*0.5f;
    const float HalfRoad = 1200.0f;
    TArray<FVector> V;
    const int32 Segments = 96;
    for (int32 S=0; S<=Segments; ++S)
    {
        const float X = -HalfLength + WorldWidth*(float)S/Segments;
        const float ZL = SampleHeight(X,-HalfRoad)+8.0f;
        const float ZR = SampleHeight(X, HalfRoad)+8.0f;
        V.Add(FVector(X,-HalfRoad,ZL));
        V.Add(FVector(X, HalfRoad,ZR));
    }
    TArray<int32> I;
    TArray<FVector> Normals;
    TArray<FVector2D> UV;
    TArray<FLinearColor> Colors;
    TArray<FProcMeshTangent> Tangents;
    for (int32 S=0; S<Segments; ++S)
    {
        const int32 A=S*2, B=A+1, C=A+2, D=A+3;
        I.Add(A); I.Add(C); I.Add(B);
        I.Add(B); I.Add(C); I.Add(D);
    }
    for (int32 S=0; S<=Segments; ++S)
    {
        UV.Add(FVector2D((float)S/Segments*36.0f,0));
        UV.Add(FVector2D((float)S/Segments*36.0f,1));
        Colors.Add(FLinearColor::White);
        Colors.Add(FLinearColor::White);
    }
    MainRoad->ClearAllMeshSections();
    MainRoad->CreateMeshSection_LinearColor(0,V,I,Normals,UV,Colors,Tangents,true);
    MainRoad->SetMaterial(0,AsphaltPBR ? AsphaltPBR : UMaterial::GetDefaultMaterial(MD_Surface));
}

void ARangHoWorldTerrain::BuildSidewalk(UProceduralMeshComponent* Mesh, float CenterY)
{
    if (!Mesh) return;
    const float HalfLength=WorldWidth*0.5f;
    const float HalfWidth=110.0f;
    const int32 Segments=64;
    TArray<FVector> V;
    TArray<int32> I;
    TArray<FVector> Normals;
    TArray<FVector2D> UV;
    TArray<FLinearColor> Colors;
    TArray<FProcMeshTangent> Tangents;
    for (int32 S=0;S<=Segments;++S)
    {
        const float X=-HalfLength+WorldWidth*(float)S/Segments;
        V.Add(FVector(X,CenterY-HalfWidth,SampleHeight(X,CenterY-HalfWidth)+17.0f));
        V.Add(FVector(X,CenterY+HalfWidth,SampleHeight(X,CenterY+HalfWidth)+17.0f));
        UV.Add(FVector2D((float)S/Segments*20.0f,0));
        UV.Add(FVector2D((float)S/Segments*20.0f,1));
        Colors.Add(FLinearColor::White);
        Colors.Add(FLinearColor::White);
    }
    for (int32 S=0;S<Segments;++S)
    {
        const int32 A=S*2,B=A+1,C=A+2,D=A+3;
        I.Add(A); I.Add(C); I.Add(B);
        I.Add(B); I.Add(C); I.Add(D);
    }
    Mesh->ClearAllMeshSections();
    Mesh->CreateMeshSection_LinearColor(0,V,I,Normals,UV,Colors,Tangents,true);
    Mesh->SetMaterial(0,SidewalkPBR ? SidewalkPBR : UMaterial::GetDefaultMaterial(MD_Surface));
}

void ARangHoWorldTerrain::ApplySurfacePhysics(UPrimitiveComponent* Component,float Friction,float Restitution)
{
    if (!Component) return;
    UPhysicalMaterial* PM = NewObject<UPhysicalMaterial>(this);
    PM->Friction=Friction;
    PM->Restitution=Restitution;
    PM->bOverrideFriction=true;
    PM->bOverrideRestitution=true;
    Component->SetPhysMaterialOverride(PM);
}

void ARangHoWorldTerrain::UpdateSurfacePhysics()
{
    const float Soil=FMath::Lerp(DrySoilFriction,WetSoilFriction,RainIntensity);
    const float Asphalt=FMath::Lerp(DryAsphaltFriction,WetAsphaltFriction,RainIntensity);
    ApplySurfacePhysics(DeltaGround,Soil,0.015f);
    ApplySurfacePhysics(MainRoad,Asphalt,0.01f);
    ApplySurfacePhysics(LeftSidewalk,FMath::Lerp(0.78f,0.58f,RainIntensity),0.01f);
    ApplySurfacePhysics(RightSidewalk,FMath::Lerp(0.78f,0.58f,RainIntensity),0.01f);
}

void ARangHoWorldTerrain::SetRainIntensity(float Intensity)
{
    RainIntensity=FMath::Clamp(Intensity,0.0f,1.0f);
    UpdateSurfacePhysics();
}

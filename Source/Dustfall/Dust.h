#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "GameFramework/Pawn.h"
#include "Dust.generated.h"

struct FRaider {
 AActor* Body;
 float HP;
 float Delay;
 float Speed;
};
UCLASS()
class ADustPawn : public APawn {
 GENERATED_BODY()
public:
 ADustPawn();
 virtual void BeginPlay() override;
 virtual void Tick(float Dt) override;
 UPROPERTY() TObjectPtr<class UCameraComponent> Lens;
 UPROPERTY() TArray<TObjectPtr<UStaticMesh>> Shapes;
 UPROPERTY() TObjectPtr<UMaterialInterface> Paint;
 TMap<FString,UMaterialInstanceDynamic*> Colors;
 TArray<FRaider> Enemies;
 AActor *Hero=nullptr,*Trace=nullptr;
 float HP=100,MaxHP=100,Energy=100,Focus=100,Shot=0,Pulse=0,Dash=0,Spawn=1,Flash=0,Hit=0;
 int32 Level=1,XP=0,Points=0,Kills=0,Power=0,Tech=0;
 int32 Need() const {return Level*2+1;}
 AActor* Group(FVector Loc,float Yaw=0);
 UStaticMeshComponent* Part(AActor* Owner,FVector Pos,FVector Size,FString Hex,int Shape=0,FRotator Rot=FRotator::ZeroRotator);
 void Arena();
 void AddEnemy(FVector Pos);
 void Strike(bool Area);
 void Upgrade(int Choice);
};
UCLASS()
class ADustHUD : public AHUD {
 GENERATED_BODY()
public:
 virtual void DrawHUD() override;
};
UCLASS()
class ADustMode : public AGameModeBase {
 GENERATED_BODY()
public:
 ADustMode();
};


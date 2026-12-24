#include "Dust.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/DirectionalLight.h"
#include "Components/DirectionalLightComponent.h"
#include "Engine/Canvas.h"
#include "GameFramework/PlayerController.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"
IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl,Dustfall,"Dustfall");
ADustMode::ADustMode(){ DefaultPawnClass=ADustPawn::StaticClass(); HUDClass=ADustHUD::StaticClass(); }
ADustPawn::ADustPawn(){
 PrimaryActorTick.bCanEverTick=true;
 SetRootComponent(CreateDefaultSubobject<USceneComponent>("Pivot"));
 Lens=CreateDefaultSubobject<UCameraComponent>("Lens");
 Lens->SetupAttachment(RootComponent);
 Lens->ProjectionMode=ECameraProjectionMode::Orthographic;
 Lens->OrthoWidth=2300;
 const FRotator R(-48,45,0);
 Lens->SetRelativeRotation(R);
 Lens->SetRelativeLocation(-R.Vector()*3200);
 for(const TCHAR* Path:{TEXT("/Engine/BasicShapes/Cube.Cube"),TEXT("/Engine/BasicShapes/Cylinder.Cylinder"),TEXT("/Engine/BasicShapes/Cone.Cone")}){
 ConstructorHelpers::FObjectFinder<UStaticMesh> Mesh(Path); Shapes.Add(Mesh.Object);
 }
 static ConstructorHelpers::FObjectFinder<UMaterialInterface> Mat(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
 Paint=Mat.Object;
}
AActor* ADustPawn::Group(FVector Loc,float Yaw){
 auto* A=GetWorld()->SpawnActor<AActor>();
 auto* Root=NewObject<USceneComponent>(A);
 A->SetRootComponent(Root); Root->RegisterComponent();
 A->SetActorLocationAndRotation(Loc,FRotator(0,Yaw,0)); return A;
}
UStaticMeshComponent* ADustPawn::Part(AActor* Parent,FVector Pos,FVector Size,FString Hex,int Shape,FRotator Rot){
 auto* C=NewObject<UStaticMeshComponent>(Parent);
 C->SetupAttachment(Parent->GetRootComponent());
 C->SetStaticMesh(Shapes[Shape]); C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
 C->SetRelativeTransform(FTransform(Rot,Pos,Size/100));
 auto*& M=Colors.FindOrAdd(Hex);
 if(!M){M=UMaterialInstanceDynamic::Create(Paint,this);M->SetVectorParameterValue("Color",FLinearColor::FromSRGBColor(FColor::FromHex(Hex)));}
 C->SetMaterial(0,M); C->RegisterComponent();return C;
}
void ADustPawn::Arena(){
 auto* L=GetWorld()->SpawnActor<ADirectionalLight>();
 L->GetLightComponent()->SetMobility(EComponentMobility::Movable);
 L->SetActorRotation(FRotator(-50,-35,0)); L->GetLightComponent()->SetIntensity(5);
 auto* Fill=GetWorld()->SpawnActor<ADirectionalLight>();
 auto* Light=Fill->GetLightComponent(); Light->SetMobility(EComponentMobility::Movable);
 Fill->SetActorRotation(FRotator(-25,155,0));Light->SetIntensity(2);Light->SetCastShadows(false);
 auto* G=Group(FVector::ZeroVector);
 Part(G,{0,0,-15},{11000,11000,30},"B77E55");
 Part(G,{0,0,1},{8500,530,2},"504F4B");
 FRandomStream R(813);
 for(int i=-18;i<=18;i++){
  Part(G,{i*180.,0,3},{95,9,1},"E3BC77");
  for(int s:{-1,1}) Part(G,{i*180.,s*245.,3},{172,6,1},"D7BF99");
 }
 for(int i=0;i<320;i++){
  double X=R.FRandRange(-3200,3200),Y=R.FRandRange(-3200,3200);
  Part(G,{X,Y,4},{R.FRandRange(10,95),R.FRandRange(5,25),2},FMath::Abs(Y)<265?"414342":(i%2?"9F6848":"CB9060"),0,FRotator(0,R.FRandRange(-40,40),0));
 }
 for(int i=-5;i<=5;i++)for(int s:{-1,1}){
  Part(G,{i*380.,s*1940.,45},{365,70,90},"76695C");
  Part(G,{s*1940.,i*380.,45},{70,365,90},"76695C");
  for(int a:{0,1})Part(G,{a?s*1940.:i*380.,a?i*380.:s*1940.,92},{a?72.:65.,a?65.:72.,4},"F6AA38");
 }
 for(int i=0;i<24;i++){
  auto* B=Group(FRotator(0,i*15,0).Vector()*R.FRandRange(2550,3100),i*15);
  float H=R.FRandRange(180,530);
  Part(B,{0,0,H/2},{390,530,H},i%2?"674D43":"655C51");
  Part(B,{0,0,H},{410,550,22},"423C39");
  for(int k=-2;k<=2;k++)Part(B,{-196,k*86.,H-76},{6,55,68},"292D31");
 }
 for(int s:{-1,1}){
  auto* Car=Group({s*870.,s*420.,6},s*15);
  Part(Car,{0,0,60},{316,145,67},"9D4429");
  Part(Car,{-24,0,116},{165,129,56},"293D40");
  Part(Car,{-24,0,147},{171,135,9},"CD6639");
  for(int a:{-1,1})for(int b:{-1,1})Part(Car,{a*103.,b*71.,34},{68,68,29},"242126",1,FRotator(0,0,90));
  for(int n=0;n<3;n++){
   auto* Drum=Group({s*(510.+n*75),-s*(540.+n%2*65),0});
   Part(Drum,{0,0,48},{65,65,96},"936140",1);
   Part(Drum,{0,0,54},{67,67,22},"E6A936",1);
   Part(Drum,{0,0,97},{56,56,3},"45382F",1);
  }
  for(int n=-2;n<=2;n++){
   auto* Pole=Group({n*880.,s*2100.,0});
   Part(Pole,{0,0,200},{23,23,400},"433634");
   Part(Pole,{0,0,366},{25,218,16},"493E32");
   for(int a:{-1,1})Part(Pole,{0,a*85.,390},{17,17,35},"9EA5A1",1);
  }
 }
}
void ADustPawn::BeginPlay(){
 Super::BeginPlay();SetActorLocation({0,0,0});Arena();
 Hero=Group(FVector::ZeroVector);
 Part(Hero,{0,0,6},{115,115,3},"42F6D3",1);
 Part(Hero,{0,0,8},{102,102,2},"293739",1);
 for(int s:{-1,1}){
  Part(Hero,{0,s*16.,35},{32,25,55},"263338");
  Part(Hero,{10,s*16.,15},{44,26,20},"1D2426");
  Part(Hero,{16,s*36.,89},{55,17,23},"147F83");
 }
 Part(Hero,{0,0,82},{46,60,65},"209493");
 Part(Hero,{-28,0,85},{24,48,55},"454133");
 Part(Hero,{0,0,132},{46,49,44},"F19C31");
 Part(Hero,{24,0,134},{6,47,16},"172731");
 Part(Hero,{27,0,135},{5,33,6},"98FFF6");
 Part(Hero,{0,0,111},{55,66,14},"E65323");
 Part(Hero,{72,17,94},{95,16,19},"202A30");
 Part(Hero,{86,17,105},{23,12,6},"E5BF77");
 Trace=Group(FVector::ZeroVector);Part(Trace,{50,0,0},{100,3,3},"FFE597");Trace->SetActorHiddenInGame(true);
 AddEnemy({680,-280,0});AddEnemy({-740,320,0});AddEnemy({155,890,0});
 UE_LOG(LogTemp,Display,TEXT("Dustfall arena ready: %d enemies"),Enemies.Num());
 if(FParse::Param(FCommandLine::Get(),TEXT("DustTest"))){
  for(auto& E:Enemies)E.Body->SetActorLocation({250,0,0});
  Strike(true);
  for(int i=0;i<3;i++)Strike(false);
  Upgrade(1);
  UE_LOG(LogTemp,Display,TEXT("DUST_TEST level=%d power=%d kills=%d points=%d"),Level,Power,Kills,Points);
 }
}
void ADustPawn::AddEnemy(FVector Pos){
 auto* B=Group(Pos);
 for(int s:{-1,1}){
  Part(B,{0,s*15.,29},{23,19,53},"3B2929");
  Part(B,{29,s*30.,69},{74,15,18},"9C4734");
  Part(B,{64,s*30.,69},{17,14,16},"EBC18C");
 }
 Part(B,{0,0,69},{42,54,59},"892F30");
 Part(B,{12,0,111},{41,43,41},"4E3236");
 Part(B,{34,0,113},{6,40,9},"FF5622");
 Enemies.Add(FRaider{B,60.f+Level*5,0,118.f+FMath::Min(Level*7,135)});
}
void ADustPawn::Upgrade(int Choice){
 if(!Points)return;
 if(Choice==1)Power++;
 if(Choice==2){MaxHP+=25;HP+=25;}
 if(Choice==3)Tech++;
 Points--;
}
void ADustPawn::Strike(bool Area){
 FVector From=Hero->GetActorLocation(),Dir=Hero->GetActorForwardVector();
 double Best=1300;int Target=-1;
 float Radius=430+Tech*35;
 for(int i=0;i<Enemies.Num();i++){
  auto& E=Enemies[i];FVector V=E.Body->GetActorLocation()-From;
  double Along=V.Dot(Dir);
  if(Area && V.Size()<Radius){E.HP-=50+Tech*18;E.Body->AddActorWorldOffset(V.GetSafeNormal()*225);}
  if(Along>0 && Along<Best && (V-Dir*Along).Size()<68){Best=Along;Target=i;}
 }
 if(!Area){
  if(Target>=0)Enemies[Target].HP-=34+Power*12;
  Trace->SetActorLocationAndRotation(From+FVector(0,0,93)+Hero->GetActorRightVector()*17,Dir.Rotation());
  Trace->SetActorScale3D({Best/100,1,1});Trace->SetActorHiddenInGame(false);Flash=.065f;Shot=.26f;
 }else{Focus-=40;Pulse=3;}
 for(int i=Enemies.Num()-1;i>=0;i--)if(Enemies[i].HP<=0){
  Enemies[i].Body->Destroy();Enemies.RemoveAtSwap(i);Kills++;XP++;
  if(XP>=Need()){XP=0;Level++;Points++;HP=MaxHP;Focus=100;}
 }
}
void ADustPawn::Tick(float Dt){
 Super::Tick(Dt);
 auto* P=Cast<APlayerController>(GetController());if(!P)return;
 P->bShowMouseCursor=true; P->CurrentMouseCursor=EMouseCursor::Crosshairs;
 auto Key=[P](FKey K){return int(P->IsInputKeyDown(K));};
 auto Tap=[P](FKey K){return P->WasInputKeyJustPressed(K);};
 if(HP<=0){if(Tap(EKeys::R))UGameplayStatics::OpenLevel(this,FName("/Engine/Maps/Entry"));return;}
 Dt=FMath::Min(Dt,.08f);
 Shot-=Dt;Pulse-=Dt;Dash-=Dt;Hit-=Dt;Spawn-=Dt;Flash-=Dt;
 if(Flash<=0)Trace->SetActorHiddenInGame(true);
 Energy=FMath::Min(100.f,Energy+18*Dt);Focus=FMath::Min(100.f,Focus+9*Dt);
 auto F=FRotator(0,45,0).Vector();
 auto Move=(F*(Key(EKeys::W)-Key(EKeys::S))+FVector(-F.Y,F.X,0)*(Key(EKeys::D)-Key(EKeys::A))).GetSafeNormal();
 double Step=Dt*440;
 if(Tap(EKeys::SpaceBar)&&Energy>=30&&Dash<=0&&!Move.IsNearlyZero()){Energy-=30;Step+=280;Dash=.55f;}
 auto Pos=GetActorLocation()+Step*Move;
 Pos.X=FMath::Clamp(Pos.X,-1840.,1840.);Pos.Y=FMath::Clamp(Pos.Y,-1840.,1840.);
 SetActorLocation(Pos);Hero->SetActorLocation(Pos);
 Lens->OrthoWidth=FMath::Clamp(Lens->OrthoWidth-160*P->GetInputAnalogKeyState(EKeys::MouseWheelAxis),1400.f,3400.f);
 FVector O,D;
 if(P->DeprojectMousePositionToWorld(O,D)&&FMath::Abs(D.Z)>.001f){
  FVector Aim=O+D*((90-O.Z)/D.Z)-Pos;Aim.Z=0;Hero->SetActorRotation(Aim.Rotation());
 }
 if(Tap(EKeys::One))Upgrade(1);
 if(Tap(EKeys::Two))Upgrade(2);
 if(Tap(EKeys::Three))Upgrade(3);
 if(Tap(EKeys::Q)&&Pulse<=0&&Focus>=40)Strike(true);
 if(Key(EKeys::LeftMouseButton)&&Shot<=0)Strike(false);
 if(Spawn<=0&&Enemies.Num()<12){
  auto V=FRotator(0,FMath::RandRange(0,359),0).Vector();
  V*=1800/FMath::Max(FMath::Abs(V.X),FMath::Abs(V.Y));
  if((V-Pos).Size()>850){AddEnemy(V);Spawn=FMath::Max(.65f,2.4f-Level*.12f);}
 }
 for(auto& E:Enemies){
  auto V=Pos-E.Body->GetActorLocation();E.Delay-=Dt;
  E.Body->SetActorRotation(V.Rotation());
  if(V.Size()>88)E.Body->AddActorWorldOffset(V.GetSafeNormal()*Dt*E.Speed);
  else if(E.Delay<=0){E.Delay=1;HP=FMath::Max(0.f,HP-12);Hit=.19f;}
 }
}
void ADustHUD::DrawHUD(){
 Super::DrawHUD(); auto* A=Cast<ADustPawn>(GetOwningPawn());if(!A||!Canvas)return;
 float W=Canvas->SizeX,H=Canvas->SizeY;
 const FLinearColor Ink(.009f,.017f,.024f,.91f),White(.94f,.92f,.82f),Amber(1,.52f,.11f),Mint(.09f,.88f,.68f),Red(.96f,.14f,.08f);
 auto T=[&](FString S,float X,float Y,FLinearColor C,float Scale=1.2f){DrawText(S,C,X,Y,nullptr,Scale);};
 if(A->Hit>0)DrawRect({1,0,0,.14f},0,0,W,H);
 if(A->Pulse>2.65f){
  FVector Last=FVector::ZeroVector;
  for(int i=0;i<=48;i++){
   auto V=Project(A->GetActorLocation()+FRotator(0,i*7.5f,0).Vector()*(430+35*A->Tech)*(3-A->Pulse)/.35f);
   if(i)DrawLine(Last.X,Last.Y,V.X,V.Y,Mint,3);
   Last=V;
  }
 }
 for(auto& E:A->Enemies){
  auto V=Project(E.Body->GetActorLocation()+FVector(0,0,155));
  DrawRect(Ink,V.X-22,V.Y,44,5);DrawRect(Red,V.X-21,V.Y+1,42*E.HP/(60+5*A->Level),3);
 }
 DrawRect(Ink,22,22,285,163);DrawRect(Amber,22,22,4,163);
 T(TEXT("DUSTFALL"),40,32,Amber,1.55f);
 T(FString::Printf(TEXT("УР. %d    /    %d"),A->Level,A->Kills),190,36,White);
 auto Bar=[&](FString Label,float Y,float Val,float Max,FLinearColor C){
  T(Label,40,Y,White,1);DrawRect({.09f,.11f,.13f},120,Y+5,119,7);DrawRect(C,120,Y+5,119*Val/Max,7);
  T(FString::FromInt(int(Val)),252,Y,C,1);
 };
 Bar(TEXT("Здоровье"),69,A->HP,A->MaxHP,Red);Bar(TEXT("Энергия"),95,A->Energy,100,Amber);
 Bar(TEXT("Заряд"),121,A->Focus,100,Mint);Bar(TEXT("Опыт"),147,A->XP,A->Need(),{.46f,.65f,1});
 DrawRect(Ink,22,H-66,540,44);
 T(TEXT("WASD  Ход     ЛКМ  Огонь     Пробел  Рывок"),36,H-53,White,1.1f);
 T(A->Pulse>0?FString::Printf(TEXT("Q   %.1f с"),A->Pulse):FString(TEXT("Q   Импульс")),416,H-53,A->Focus>=40?Mint:Red);
 if(A->Points){
  DrawRect(Ink,W-292,22,270,144);
  T(FString::Printf(TEXT("Улучшения  /  %d"),A->Points),W-274,35,Amber);
  T(TEXT("[1]   Урон винтовки +12"),W-274,68,White);
  T(TEXT("[2]   Здоровье +25"),W-274,97,White);
  T(TEXT("[3]   Мощность импульса"),W-274,126,White);
 }
 if(A->HP<=0){
  DrawRect(Ink,0,0,W,H);
  T(TEXT("СИГНАЛ ПОТЕРЯН"),W/2-132,H/2-62,Amber,2);
  T(FString::Printf(TEXT("Уровень %d    /    Убито %d"),A->Level,A->Kills),W/2-102,H/2,White);
  T(TEXT("[R]   Начать заново"),W/2-92,H/2+40,Mint);
 }
}



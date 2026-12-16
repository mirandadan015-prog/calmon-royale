#include "Animation/AnimSequence.h"
#include "Animation/AnimInstance.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/PoseableMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
namespace CRIA { bool Preparar(int); }
namespace CRPoses
{
struct FSerie
{
    TArray<TWeakObjectPtr<ACRModelo>> Modelos;
    TArray<TWeakObjectPtr<USkeletalMeshComponent>> Guias;
    TArray<FVector> Maos;
    int Indice=-1;
    double Comeco=0;
    int Rodar(UWorld* W,APlayerController* PC,UCRFluxoPartidaComponent* J,double Agora,TFunctionRef<void(const TCHAR*)> Foto)
    {
        const TCHAR* Testes[]={TEXT("Parado"),TEXT("Corrida"),TEXT("Pulo"),TEXT("Agachado"),TEXT("Mira"),TEXT("Recarga"),TEXT("Queda"),TEXT("Paraquedas"),TEXT("Festa"),TEXT("Forro")};
        const TCHAR* Clips[]={TEXT("Locomotion/Unarmed/MM_Unarmed_Idle_Ready"),TEXT("Locomotion/Unarmed/MM_Unarmed_Jog_Fwd"),TEXT("Locomotion/Unarmed/MM_Unarmed_Jump_Start"),TEXT("Locomotion/Unarmed/MM_Unarmed_Crouch_Idle"),TEXT("Locomotion/Rifle/MM_Rifle_Idle_ADS"),TEXT("Actions/MM_Rifle_Reload"),TEXT("Locomotion/Unarmed/MM_Unarmed_Jump_Fall_Loop"),TEXT("Locomotion/Unarmed/MM_Unarmed_Jump_Apex")};
        if(Indice<0)
        {
            if(J->Lista.Num()<30||J->Restante()>13)return 0;
            J->Limite+=70;
            auto Centro=PC->GetPawn()->GetActorLocation()+FVector(0,0,1700);
            auto* Camera=W->SpawnActor<ACameraActor>(Centro+FVector(-720,0,99),FRotator(-.8,0,0));
            Camera->GetCameraComponent()->SetFieldOfView(59);Camera->GetCameraComponent()->SetConstraintAspectRatio(false);
            auto* Luz=NewObject<UPointLightComponent>(Camera);Luz->SetupAttachment(Camera->GetRootComponent());Luz->SetRelativeLocation(FVector(440,0,140));Luz->SetIntensity(16000);Luz->SetAttenuationRadius(850);Luz->SetCastShadows(false);Luz->RegisterComponent();
            PC->SetViewTarget(Camera);
            for(const TCHAR* Id:{TEXT("Base"),TEXT("Pistolinha"),TEXT("Terno"),TEXT("Verde"),TEXT("Vaqueiro"),TEXT("Guardiao"),TEXT("Noturno"),TEXT("Piloto"),TEXT("Elite")})
            {
                FString Dir=FString(TEXT("/CalmonRoyale/IA/"))+Id+TEXT("/");
                if(!FPackageName::DoesPackageExist(Dir+TEXT("SK_IA_")+Id))continue;
                auto* Mesh=LoadObject<USkeletalMesh>(nullptr,*(Dir+TEXT("SK_IA_")+Id+TEXT(".SK_IA_")+Id));
                auto* Classe=LoadClass<UAnimInstance>(nullptr,*(Dir+TEXT("ABP_CR_PersonagemIA_")+Id+TEXT(".ABP_CR_PersonagemIA_")+Id+TEXT("_C")));
                if(!Mesh||!Classe)return -1;
                auto* M=W->SpawnActor<ACRModelo>(Centro+FVector(0,111*(Modelos.Num()-2.5),0),FRotator(0,96,0));
                auto* Guia=NewObject<USkeletalMeshComponent>(M);
                Guia->SetupAttachment(M->GetRootComponent());Guia->SetSkeletalMesh(LoadObject<USkeletalMesh>(nullptr,TEXT("/Game/Characters/Heroes/Mannequin/Meshes/SKM_Manny.SKM_Manny")));
                Guia->SetCollisionEnabled(ECollisionEnabled::NoCollision);Guia->SetVisibility(false,false);
                Guia->VisibilityBasedAnimTickOption=EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;Guia->RegisterComponent();
                auto* D=NewObject<UCRSkinDefinition>(M);D->CorpoInteiro=Mesh;D->AnimBP=Classe;
                M->Vestir(D,Guia);Modelos.Add(M);Guias.Add(Guia);
            }
            if(Modelos.Num()<6)return -1;
            Indice=0;
        }
        if(Indice==10)return 1;
        if(!Comeco)
        {
            Comeco=Agora;
            if(Indice<8)
            {
                FString Caminho=FString(TEXT("/Game/Characters/Heroes/Mannequin/Animations/"))+Clips[Indice];
                FString Nome=FPackageName::GetShortName(Caminho);
                auto* Anim=LoadObject<UAnimSequence>(nullptr,*(Caminho+TEXT(".")+Nome));
                if(!Anim)return -1;
                for(auto& G:Guias)G->PlayAnimation(Anim,true);
            }
            else for(auto& M:Modelos)M->Gesto(Indice-7);
            return 0;
        }
        if(Agora-Comeco<1.15)return 0;
        int Moveis=0;
        for(int I=0;I<Modelos.Num();I++)
        {
            auto* M=Modelos[I].Get();if(!M||!M->Corpo->GetAnimInstance())return -1;
            USkinnedMeshComponent* C=Indice>=8?static_cast<USkinnedMeshComponent*>(M->Pose):M->Corpo.Get();
            auto Ponto=[C](FName Osso){return C->GetSocketTransform(Osso,RTS_Component).GetLocation();};
            auto Mao=Ponto(TEXT("hand_r"));auto Pe=Ponto(TEXT("foot_r"));auto Cab=Ponto(TEXT("head"));
            if(!Indice)Maos.Add(Mao);
            double D=FVector::Dist(Maos[I],Mao);Moveis+=D>1.2;
            UE_LOG(LogTemp,Display,TEXT("CR_POSE %s %d mao=%.2f pe=%.1f cabeca=%.1f socket=%d"),Testes[Indice],I,D,Pe.Z,Cab.Z,Guias[I]->DoesSocketExist(TEXT("weapon_r")));
            if(Cab.ContainsNaN()||Pe.ContainsNaN()||Mao.ContainsNaN()||Cab.Z<40||Cab.Z>255)return -1;
        }
        Foto(Testes[Indice]);
        if((Indice==1||Indice==3||Indice==8||Indice==9)&&Moveis!=Modelos.Num())return -1;
        Indice++;Comeco=0;return 0;
    }
};
}

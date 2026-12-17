#include "CRVoo.h"
#include "Equipment/LyraQuickBarComponent.h"
#include "Inventory/LyraInventoryItemInstance.h"
namespace CRBolsa { ULyraQuickBarComponent* Barra(AActor*); }
namespace CRMover
{
static int Arma(ACharacter* P)
{
    if(P->GetController())if(auto* Bar=CRBolsa::Barra(P->GetController()))
    {
        auto Lista=Bar->GetSlots();int I=Bar->GetActiveSlotIndex();
        if(Lista.IsValidIndex(I)&&Lista[I])
        {
            auto N=GetNameSafe(Lista[I]->GetItemDef().GetGCPtr().Get());
            return N.Contains(TEXT("Pistol"))?1:N.Contains(TEXT("Shotgun"))?3:2;
        }
    }
    return 0;
}
// Solução analítica em espaço da malha. O polo define para onde o cotovelo ou o joelho dobra.
static void Cadeia(TArray<FTransform>& Local,const TArray<FTransform>& Comp,int A,int B,int C,FVector Alvo,FVector Polo)
{
    FVector Raiz=Comp[A].GetLocation(),V=Comp[B].GetLocation()-Raiz,U=Comp[C].GetLocation()-Comp[B].GetLocation();
    const double L=V.Length(),R=U.Length();
    if(L<1||R<1)return;
    FVector Dir=(Alvo-Raiz).GetSafeNormal();
    double D=FMath::Clamp((Alvo-Raiz).Length(),FMath::Abs(L-R)+.2,L+R-.1);
    FVector Lat=(Polo-Dir*FVector::DotProduct(Polo,Dir)).GetSafeNormal();
    double M=(L*L+D*D-R*R)/(2*D);
    FVector Junta=Dir*M+Lat*FMath::Sqrt(FMath::Max(0.,L*L-M*M));
    FQuat Q=FQuat::FindBetweenVectors(V,Junta),T=FQuat::FindBetweenVectors(Q.RotateVector(U),Dir*D-Junta);
    FQuat QA=Comp[A].GetRotation(),QB=Comp[B].GetRotation();
    Local[A].SetRotation((Local[A].GetRotation()*QA.Inverse()*Q*QA).GetNormalized());
    Local[B].SetRotation(((Q*QA).Inverse()*T*Q*QB).GetNormalized());
    Local[C].SetRotation(((T*Q*QB).Inverse()*Comp[C].GetRotation()).GetNormalized());
}
}
void ACRModelo::Passageiro(float Passo6,float Forca6,bool Sentado6,bool Pagar6)
{
    if(!Ativo||!Corpo->GetSkeletalMeshAsset())return;
    auto* Mesh=Corpo->GetSkeletalMeshAsset();
    if(Pose->GetSkinnedAsset()!=Mesh)
    {
        Pose->SetSkinnedAssetAndUpdate(Mesh);Pose->SetComponentTickEnabled(true);Pose->SetVisibility(true);
        Corpo->SetVisibility(false);if(!Ativo->CorpoInteiro)Roupa->SetLeaderPoseComponent(Pose,true);
    }
    const auto& Ref=Mesh->GetRefSkeleton();
    auto& Os=Pose->BoneSpaceTransforms;
    TArray<FTransform> L=Ref.GetRefBonePose(),C;
    if(Os.Num()!=L.Num())return;
    auto Id=[&](FName N){return Ref.FindBoneIndex(N);};
    int Pel=Id(TEXT("pelvis"));if(Pel<0)return;
    C.SetNumUninitialized(L.Num());
    auto Montar=[&](){for(int J=0;J<L.Num();J++){int K=Ref.GetParentIndex(J);C[J]=K<0?L[J]:L[J]*C[K];}};
    Montar();
    int Pai=Ref.GetParentIndex(Pel);
    if(Pai>=0)L[Pel].AddToTranslation(C[Pai].InverseTransformVector({0,0,Sentado6?56-C[Pel].GetLocation().Z:sin(Passo6*2)*Forca6*1.7+sin(Passo6*.4)*.8}));
    Montar();
    for(int I=0;I<2;I++)
    {
        int T=Id(I?TEXT("thigh_r"):TEXT("thigh_l")),J=Id(I?TEXT("calf_r"):TEXT("calf_l")),Pe=Id(I?TEXT("foot_r"):TEXT("foot_l"));
        int O=Id(I?TEXT("upperarm_r"):TEXT("upperarm_l")),E=Id(I?TEXT("lowerarm_r"):TEXT("lowerarm_l")),M=Id(I?TEXT("hand_r"):TEXT("hand_l"));
        if(FMath::Min(FMath::Min3(T,J,Pe),FMath::Min3(O,E,M))<0)continue;
        double S=C[O].GetLocation().X>0?1.:-1.,A=S*sin(Passo6)*Forca6;
        CRMover::Cadeia(L,C,T,J,Pe,FVector(S*14,Sentado6?39:A*33,12+FMath::Max(0.,cos(Passo6)*S)*14*Forca6),FVector(.08*S,1,0));
        FVector Mao=C[O].GetLocation()+FVector(6*S,Sentado6?31.:Pagar6&&I?52.:9.-A*26,Sentado6?-32.:Pagar6&&I?-17.+sin(Passo6)*5.:-55.+12*Forca6);
        CRMover::Cadeia(L,C,O,E,M,Mao,FVector(.48*S,-.6,-1));
    }
    for(int I=0;I<L.Num();I++)Os[I]=L[I];
    Pose->MarkRefreshTransformDirty();
}
void ACRModelo::Mover(float Dt)
{
    ACharacter* P=Guia?Cast<ACharacter>(Guia->GetOwner()):nullptr;
    if(!P||!Ativo||!UCRPontos::Ativo(GetWorld()))return;
    auto* Mov=P->GetCharacterMovement();
    auto* PC=Cast<APlayerController>(P->GetController());
    bool Eu=PC&&PC->IsLocalController();
    auto* Jog=GetWorld()->GetFirstPlayerController();
    bool Proximo6=Eu||(Jog&&Jog->GetPawn()&&FVector::DistSquared(P->GetActorLocation(),Jog->GetPawn()->GetActorLocation())<FMath::Square(2800.));
    if(!Proximo6||P->IsHidden()||!Mov)
    {
        if(Ativo6){Pose->SetVisibility(false);Corpo->SetVisibility(true);if(!Ativo->CorpoInteiro)Roupa->SetLeaderPoseComponent(Guia,true);Ativo6=false;}
        return;
    }
    auto* Mesh=Corpo->GetSkeletalMeshAsset();if(!Mesh)return;
    if(!Ativo6||Pose->GetSkinnedAsset()!=Mesh)
    {
        Pose->SetSkinnedAssetAndUpdate(Mesh);
        Pose->SetVisibility(true);Pose->SetComponentTickEnabled(true);Corpo->SetVisibility(false);
        if(!Ativo->CorpoInteiro)Roupa->SetLeaderPoseComponent(Pose,true);
        Ativo6=true;
    }
    const auto& Ref=Mesh->GetRefSkeleton();
    const auto& Base=Ref.GetRefBonePose();
    auto& Ossos=Pose->BoneSpaceTransforms;
    if(Ossos.Num()!=Base.Num())return;
    auto Id=[&](FName N){return Ref.FindBoneIndex(N);};
    int Pel=Id(TEXT("pelvis")),Torso=Id(TEXT("spine_03"));
    if(Pel<0||Torso<0)return;
    Dt=FMath::Clamp(Dt,.001f,.09f);
    const auto* V=P->FindComponentByClass<UCRVooComponent>();
    const bool Livre=V&&V->Estado==ECRVoo::Livre,Aberto=V&&V->Estado==ECRVoo::Aberto;
    const bool Ar=Mov->IsFalling()||Livre||Aberto;
    FVector Vel=P->GetActorTransform().InverseTransformVectorNoScale(P->GetVelocity());
    float Yaw=P->GetActorRotation().Yaw;
    float Giro=FMath::FindDeltaAngleDegrees(UltimoYaw,Yaw)/Dt;UltimoYaw=Yaw;
    auto Suave=[&](float& X,float Alvo){X=FMath::FInterpTo(X,Alvo,Dt,13.f);};
    Suave(Inclina,FMath::Clamp(Giro/270.f,-1.f,1.f));
    Suave(Velocidade,FMath::Min(850.f,float(Vel.Size2D())));
    int Arm=CRMover::Arma(P);
    if(Arm!=Arma6){Troca6=1;Arma6=Arm;}
    Troca6=FMath::Max(0.f,Troca6-Dt*4.f);
    Suave(Mira6,Arm?1.f:0.f);
    if(Eu&&Arm&&PC->IsInputKeyDown(EKeys::LeftMouseButton)&&Rec6<=0)Rec6=.13f;
    Rec6=FMath::Max(0.f,Rec6-Dt);
    float Recuo=FMath::Sin(Rec6*24);
    if(NoAr&&!Ar)Pouso6=.32f;
    NoAr=Ar;Pouso6=FMath::Max(0.f,Pouso6-Dt);
    Suave(Baixo6,P->bIsCrouched?1:0);
    Suave(Salto6,Ar?1:0);
    auto* Moda=P->FindComponentByClass<UCRTrajes>();
    Suave(Deita6,Moda&&Moda->Deitado&&!Ar?1:0);
    float Forca=FMath::Clamp(Velocidade/345.f+FMath::Abs(Inclina)*.48f,0.f,1.f);
    float Corrida=FMath::Clamp((Velocidade-310.f)/390.f,0.f,1.f);
    Passada+=Dt*(6.9f+Velocidade*.012f);
    float A=FMath::Sin(Passada),B=FMath::Cos(Passada),Resp=FMath::Sin(GetWorld()->GetTimeSeconds()*2.8f);
    float Esc=Ativo->CorpoInteiro?Ativo->Altura/180.f:1.f;
    FTransform Mundo=Guia->GetComponentTransform();
    const FVector Piso=P->GetActorLocation()-FVector(0,0,P->GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
    Mundo.SetLocation(Piso);
    Pose->SetWorldTransform(Mundo);
    TArray<FTransform> L=Base,C;C.SetNumUninitialized(L.Num());
    auto Montar=[&](){for(int I=0;I<L.Num();++I){int Pai=Ref.GetParentIndex(I);C[I]=Pai<0?L[I]:L[I]*C[Pai];}};
    Montar();
    FVector Solas[2]={FVector::ZeroVector,FVector::ZeroVector};
    for(int I=0;I<2;++I){int Osso=Id(I?TEXT("foot_r"):TEXT("foot_l"));if(Osso>=0)Solas[I]=C[Osso].GetLocation();}
    auto Girar=[&](int I,FVector Eixo,double Ang)
    {
        FQuat Q=C[I].GetRotation();
        L[I].SetRotation((L[I].GetRotation()*Q.Inverse()*FQuat(Eixo,FMath::DegreesToRadians(Ang))*Q).GetNormalized());
    };
    const float Flex=FMath::Sin(Pouso6*9.817f);
    float Alt=-(3+31*Baixo6+Flex*18+Forca*(2+3*B*B))+Resp*.45f;
    bool Pilotando=ACRVeiculo::Atual(P)!=nullptr;
    float Dobra=Deita6;
    float Velame6=Aberto?V->Inflar:0;
    float Queda6=Livre?75+V->Avanco*39:Aberto?75*(1-Velame6):0;
    if(Ar&&(Livre||Aberto))Girar(Torso,FVector::RightVector,V->Curva*19+FMath::Sin(V->TempoAr*3)*3);
    L[Pel].AddToTranslation(FVector(0,-6*Baixo6,Alt-57*Dobra)*Esc);
    Girar(Pel,FVector::ForwardVector,-89*Dobra-Queda6);
    Girar(Torso,FVector::ForwardVector,-Corrida*12-12*Baixo6+Resp*.85f+Recuo*3+12*Dobra);
    Girar(Torso,FVector::RightVector,-Inclina*9);
    Girar(Torso,FVector::UpVector,Inclina*11);
    Montar();
    FVector Frente=Mundo.InverseTransformVectorNoScale(P->GetVelocity()).GetSafeNormal2D();
    if(Frente.IsNearlyZero())Frente=FVector(0,1,0);
    for(int I=0;I<2;I++)
    {
        int T=Id(I?TEXT("thigh_r"):TEXT("thigh_l")),J=Id(I?TEXT("calf_r"):TEXT("calf_l")),Pe=Id(I?TEXT("foot_r"):TEXT("foot_l"));
        int O=Id(I?TEXT("upperarm_r"):TEXT("upperarm_l")),E=Id(I?TEXT("lowerarm_r"):TEXT("lowerarm_l")),M=Id(I?TEXT("hand_r"):TEXT("hand_l"));
        if(FMath::Min(FMath::Min3(T,J,Pe),FMath::Min3(O,E,M))<0)continue;
        double S=C[O].GetLocation().X>0?1.:-1.;
        double Fase=A*S,Eleva=FMath::Max(0.,B*S)*Forca;
        FVector AlvoPe=FVector(S*(13+Baixo6*4)*Esc,S*4*Esc,Solas[I].Z-1.9)+Frente*Fase*Forca*(22+Corrida*14)*(1-Dobra)*Esc;
        AlvoPe.Z+=Eleva*(10+Corrida*18)*Esc;
        if(!Ar&&Dobra<.1f)
        {
            FVector Pt=Mundo.TransformPosition(AlvoPe);
            FHitResult Hit;
            FCollisionQueryParams Param(SCENE_QUERY_STAT(PeCR),false,P);
            bool Ok=GetWorld()->LineTraceSingleByChannel(Hit,Pt+FVector(0,0,29),Pt-FVector(0,0,65),ECC_Visibility,Param);
            Suave(Pes6[I],Ok?FMath::Clamp(float(Hit.ImpactPoint.Z-Piso.Z),-19.f,27.f):0.f);
            AlvoPe.Z+=Pes6[I];
        }
        AlvoPe=FMath::Lerp(AlvoPe,FVector(S*14,S*22-9,20+(S>0?16:0)+FMath::Clamp(Vel.Z*.022,-6.,10.))*Esc,Salto6);
        AlvoPe=FMath::Lerp(AlvoPe,FVector(S*18,-81+S*A*9,13)*Esc,Dobra);
        FVector Ombro=C[O].GetLocation();
        FVector Mao=Ombro+FVector(S*5,10-Fase*Forca*34,-54+Forca*14+Corrida*9)*Esc;
        Mao.Z+=Salto6*18;
        if(Mira6>.005f)
        {
            FVector Punho=Mundo.InverseTransformPosition(Guia->GetSocketLocation(I?TEXT("hand_r"):TEXT("hand_l")));
            if(!I)Punho+=FVector(S*(Arm==1?2:4),Arm==3?3:Arm==1?-2:1,Arm==1?-1:2);
            Punho+=FVector(0,Arm==1?2.5:1.,Arm==1?1.2:0.);
            Punho.Z-=Troca6*14+Recuo*2;
            Mao=FMath::Lerp(Mao,Punho,Mira6);
        }
        Mao=FMath::Lerp(Mao,FVector(S*25,64-A*S*11,12)*Esc,Dobra);
        if(Livre||Aberto)
        {
            Mao=FMath::Lerp(FVector(S*79,27,101),FVector(S*37,23,179),Velame6)*Esc;
            AlvoPe=FMath::Lerp(FVector(S*38,-75,117+V->Avanco*36),FVector(S*16,24+A*7,22),Velame6)*Esc;
        }
        if(Pilotando)
        {
            AlvoPe=FVector(S*25,16,46)*Esc;Mao=FVector(S*35,48,109)*Esc;
        }
        CRMover::Cadeia(L,C,T,J,Pe,AlvoPe,FVector(S*.18,1,.07));
        CRMover::Cadeia(L,C,O,E,M,Mao,FVector(S*.53,-.4,-1));
        // A orientação do punho é independente da extensão e do polo do cotovelo.
        if(Mira6>.001f&&!Livre&&!Aberto)
        {
            const FQuat Braco=C[O].GetRotation()*Base[O].GetRotation().Inverse()*L[O].GetRotation()*L[E].GetRotation();
            const FQuat Pulso=C[M].GetRotation();
            FQuat Alinha=FQuat(FVector::ForwardVector,FMath::DegreesToRadians(I?95.:100.))*Pulso;
            FName Dedo=I?TEXT("middle_01_r"):TEXT("middle_01_l");
            int Ind=Id(Dedo);
            if(Ind>=0&&Guia->DoesSocketExist(Dedo))
            {
                FVector De=C[Ind].GetLocation()-C[M].GetLocation();
                FVector Para=Guia->GetSocketTransform(Dedo,RTS_Component).GetLocation()-Guia->GetSocketTransform(I?TEXT("hand_r"):TEXT("hand_l"),RTS_Component).GetLocation();
                if(De.SizeSquared()>1&&Para.SizeSquared()>1)
                    Alinha=FQuat::FindBetweenVectors(Alinha.RotateVector(Pulso.UnrotateVector(De)),Para)*Alinha;
            }
            if(!Ativo->CorpoInteiro)Alinha=Guia->GetSocketTransform(I?TEXT("hand_r"):TEXT("hand_l"),RTS_Component).GetRotation();
            L[M].SetRotation((Braco.Inverse()*FQuat::Slerp(Pulso,Alinha,Mira6)).GetNormalized());
        }
    }
    float Alpha=FMath::Min(1.f,Dt*21);
    for(int I=0;I<L.Num();++I)Ossos[I].Blend(Ossos[I],L[I],Alpha);
    Pose->MarkRefreshTransformDirty();
}

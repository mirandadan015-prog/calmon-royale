auto Parte=[this](const TCHAR* Nome,FVector Centro)
    {
        auto* P=CreateDefaultSubobject<UStaticMeshComponent>(FName(Nome));
        P->SetupAttachment(RootComponent);
        P->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        P->SetCanEverAffectNavigation(false);
        P->SetCastShadow(false);
        P->SetRelativeLocation(Centro);
        return P;
    };
    Casco=Parte(TEXT("Feira"),FVector::ZeroVector);
    HeliceA=Parte(TEXT("Esquerda"),{349,-352,85});
    HeliceB=Parte(TEXT("Direita"),{349,352,85});
    Motor=CreateDefaultSubobject<UAudioComponent>(TEXT("MotorFeira"));
    Motor->SetupAttachment(RootComponent);
    Motor->bAutoActivate=false;
}

void ACRAviao::BeginPlay()
{
    Super::BeginPlay();
    if(GetNetMode()==NM_DedicatedServer)return;
    Casco->SetStaticMesh(LoadObject<UStaticMesh>(nullptr,TEXT("/CalmonRoyale/Voo/SM_CR_Feira.SM_CR_Feira")));
    auto* Helice=LoadObject<UStaticMesh>(nullptr,TEXT("/CalmonRoyale/Voo/SM_CR_Helice.SM_CR_Helice"));
    HeliceA->SetStaticMesh(Helice);HeliceB->SetStaticMesh(Helice);
    for(auto* Parte:{Casco.Get(),HeliceA.Get(),HeliceB.Get()})CRModelo::Pintar(Parte);
    if(!Casco->GetStaticMesh()||!Helice) UE_LOG(LogTemp,Error,TEXT("CR_R2 Modelo de voo ausente"));
    if(!GetWorld()->AllowAudioPlayback())return;
    auto* Som=NewObject<USoundWaveProcedural>(Motor);
    Som->SetSampleRate(22050); Som->NumChannels=1;
    Som->Duration=INDEFINITELY_LOOPING_DURATION;
    // Pulsos de escape irregulares e ruído de fluxo de ar, sem gravações externas.
    FRandomStream Aleatorio(9801);
    TArray<int16> Amostras;
    Amostras.SetNumUninitialized(22050*2);
    float Fluxo=0;
    for(int I=0;I<Amostras.Num();I++)
    {
        const float T=float(I)/22050;
        Fluxo=.81f*Fluxo+.19f*Aleatorio.FRandRange(-1,1);
        const float P1=FMath::Frac(73.f*T+.10f*FMath::Sin(PI*3*T));
        const float P2=FMath::Frac(74.5f*T+.14f*FMath::Sin(PI*4*T));
        Amostras[I]=int16(7400*(FMath::Exp(-12*P1)+FMath::Exp(-12*P2)-.167f)+11200*Fluxo);
    }
    for(int I=0;I<32;I++) Som->QueueAudio(reinterpret_cast<const uint8*>(Amostras.GetData()),Amostras.Num()*sizeof(int16));
    Motor->SetSound(Som);
    Motor->Play();
}

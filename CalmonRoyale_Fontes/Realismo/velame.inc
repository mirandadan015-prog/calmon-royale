Cobertura=NewObject<UStaticMeshComponent>(P);
        Cobertura->SetupAttachment(P->GetRootComponent());
        Cobertura->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Cobertura->SetCanEverAffectNavigation(false);
        Cobertura->SetCastShadow(false);
        Cobertura->SetStaticMesh(LoadObject<UStaticMesh>(nullptr,TEXT("/CalmonRoyale/Voo/SM_CR_Velame.SM_CR_Velame")));
        Cobertura->RegisterComponent();
        CRModelo::Pintar(Cobertura,Indice);

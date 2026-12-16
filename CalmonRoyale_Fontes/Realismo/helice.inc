if(HeliceA && HeliceB && GetNetMode()!=NM_DedicatedServer)
    {
        const float Angulo=FMath::Fmod(GetWorld()->GetTimeSeconds()*1740,360.f);
        HeliceA->SetRelativeRotation(FRotator(0,0,Angulo));
        HeliceB->SetRelativeRotation(FRotator(0,0,-Angulo+47));
        if(auto* PC=GetWorld()->GetFirstPlayerController())
        {
            FVector Olho;FRotator Rot;
            PC->GetPlayerViewPoint(Olho,Rot);
            Motor->SetVolumeMultiplier(.42f*FMath::Clamp(1.f-float(FVector::Distance(Olho,GetActorLocation()))/25000.f,0.f,1.f));
        }
    }

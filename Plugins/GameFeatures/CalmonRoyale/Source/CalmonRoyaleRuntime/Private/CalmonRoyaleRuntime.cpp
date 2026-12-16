#include "Modules/ModuleManager.h"
#if WITH_EDITOR
namespace CRRealismo { void Registrar(); }
namespace CRTeste { void Registrar(); }
#endif

class FCalmonRoyaleRuntime final : public IModuleInterface
{
public:
    virtual void StartupModule() override
    {
#if WITH_EDITOR
        if (GIsEditor && !IsRunningCommandlet()) { CRTeste::Registrar(); CRRealismo::Registrar(); }
#endif
    }
};
IMPLEMENT_MODULE(FCalmonRoyaleRuntime, CalmonRoyaleRuntime)

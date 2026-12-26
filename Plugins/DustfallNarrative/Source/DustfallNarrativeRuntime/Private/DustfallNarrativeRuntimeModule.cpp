#include "Modules/ModuleManager.h"
#include "Logging/LogMacros.h"

DEFINE_LOG_CATEGORY_STATIC(LogDustfallNarrativeRuntime, Log, All);

class FDustfallNarrativeRuntimeModule final : public IModuleInterface
{
public:
    virtual void StartupModule() override
    {
        UE_LOG(LogDustfallNarrativeRuntime, Log, TEXT("Module started"));
    }
};

IMPLEMENT_MODULE(FDustfallNarrativeRuntimeModule, DustfallNarrativeRuntime)

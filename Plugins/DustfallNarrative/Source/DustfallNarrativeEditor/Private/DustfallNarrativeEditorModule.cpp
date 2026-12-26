#include "Modules/ModuleManager.h"
#include "Logging/LogMacros.h"

DEFINE_LOG_CATEGORY_STATIC(LogDustfallNarrativeEditor, Log, All);

class FDustfallNarrativeEditorModule final : public IModuleInterface
{
public:
    virtual void StartupModule() override
    {
        UE_LOG(LogDustfallNarrativeEditor, Log, TEXT("Module started"));
    }
};

IMPLEMENT_MODULE(FDustfallNarrativeEditorModule, DustfallNarrativeEditor)

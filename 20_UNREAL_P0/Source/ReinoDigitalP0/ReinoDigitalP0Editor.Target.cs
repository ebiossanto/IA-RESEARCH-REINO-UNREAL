using UnrealBuildTool;
using System.Collections.Generic;

public class ReinoDigitalP0EditorTarget : TargetRules
{
    public ReinoDigitalP0EditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V6;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
        ExtraModuleNames.Add("ReinoDigitalP0");
    }
}

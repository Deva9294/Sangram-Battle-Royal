using UnrealBuildTool;
using System.Collections.Generic;

public class SANGRAMTarget : TargetRules
{
    public SANGRAMTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6;
        ExtraModuleNames.Add("SANGRAM");
    }
}

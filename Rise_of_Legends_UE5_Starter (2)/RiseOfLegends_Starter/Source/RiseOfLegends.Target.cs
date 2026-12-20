using UnrealBuildTool;
using System.Collections.Generic;

public class RiseOfLegendsTarget : TargetRules
{
    public RiseOfLegendsTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("RiseOfLegends");
    }
}

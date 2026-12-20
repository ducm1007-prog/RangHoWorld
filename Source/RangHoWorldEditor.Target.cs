using UnrealBuildTool;
using System.Collections.Generic;

public class RangHoWorldEditorTarget : TargetRules
{
    public RangHoWorldEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("RangHoWorld");
    }
}
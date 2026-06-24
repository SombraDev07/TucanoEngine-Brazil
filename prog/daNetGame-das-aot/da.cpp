// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <fstream>
#include <osApiWrappers/tuc_direct.h>
#include <perfMon/tuc_cpuFreq.h>
#include <daScript/daScript.h>
#include <daScript/daScriptModule.h>
#include <ecs/scripts/dasEs.h>
#include <dasModules/dasFsFileAccess.h>

namespace das
{
void install_das_crash_handler() {}
} // namespace das

void foo() { dd_get_fname(""); } //== pull in directoryService.obj

void require_project_specific_modules()
{
  if (!das::Module::require("TucanoMath"))
  {
    NEED_MODULE(TucanoMath);
  }
  if (!das::Module::require("TucanoDataBlock"))
  {
    NEED_MODULE(TucanoDataBlock);
  }
  if (!das::Module::require("TucanoSystem"))
  {
    NEED_MODULE(TucanoSystem);
  }
  if (!das::Module::require("ecs"))
  {
    NEED_MODULE(ECS);
  }

  NEED_MODULE(TucanoTexture3DModule)
  NEED_MODULE(TucanoResPtr)
  NEED_MODULE(TucanoDriver3DModule)
  NEED_MODULE(TucanoShaders)
  NEED_MODULE(PriorityShadervarModule)
  NEED_MODULE(TucanoStdGuiRender)
  NEED_MODULE(TucanoTime)
  NEED_MODULE(TucanoBase64)
  NEED_MODULE(TucanoMathUtils)
  NEED_MODULE(GameMathModule)
  NEED_MODULE(TucanoConsole)
  NEED_MODULE(Module_dasQUIRREL)
  NEED_MODULE(TucanoQuirrelModule)
  NEED_MODULE(TucanoInputModule)
  NEED_MODULE(TucanoRandom)
  NEED_MODULE(TucanoFiles)
  NEED_MODULE(TucanoFindFiles)
  NEED_MODULE(TucanoResources)
  NEED_MODULE(TucanoEditorModule)
  NEED_MODULE(RebuildNavMeshModule)
  NEED_MODULE(GridModule)
  NEED_MODULE(Module_JsonWriter)
  NEED_MODULE(Module_RapidJson)
  NEED_MODULE(JsonUtilsModule)
  NEED_MODULE(RegExpModule)
  NEED_MODULE(AppTimeModule)
  NEED_MODULE(DngAppModule)
  NEED_MODULE(DngLevelModule)
  NEED_MODULE(DngGameObjectModule)
  NEED_MODULE(FxModule)
  NEED_MODULE(SceneModule)
  NEED_MODULE(WorldRendererModule)
  NEED_MODULE(GamePhysModule)
  NEED_MODULE(GeomNodeTreeModule)
  NEED_MODULE(PhysDeclModule)
  NEED_MODULE(AnimV20)
  NEED_MODULE(CollRes)
  NEED_MODULE(RendInstModule)
  NEED_MODULE(DacollModule)
  NEED_MODULE(ProjectiveDecalsModule)
  NEED_MODULE(BitStreamModule)
  NEED_MODULE(NetModule)
  NEED_MODULE(DngNetModule)
  NEED_MODULE(ClientNetModule)
  NEED_MODULE(DngNetPhysModule)
  NEED_MODULE(SoundEventModule)
  NEED_MODULE(SoundStreamModule)
  NEED_MODULE(SoundSystemModule)
  NEED_MODULE(SoundHashModule)
  NEED_MODULE(SoundPropsModule)
  NEED_MODULE(SoundNetPropsModule)
  NEED_MODULE(ZonesModule)
  NEED_MODULE(GpuReadbackQueryModule)
  NEED_MODULE(HeightmapQueryManagerModule)
  NEED_MODULE(PortalRendererModule)
  NEED_MODULE(LandMeshModule)
  NEED_MODULE(CollisionTracesModule)
  NEED_MODULE(GridCollisionModule)
  NEED_MODULE(DngActorModule)
  NEED_MODULE(PlayerModule)
  NEED_MODULE(GameTimersModule)
  NEED_MODULE(LagCatcherModule)
  NEED_MODULE(DaSkiesModule)
  NEED_MODULE(PhysVarsModule)
  NEED_MODULE(StreamingModule)
  NEED_MODULE(ECSGlobalTagsModule)
  NEED_MODULE(CurrentCircuitModule)
  NEED_MODULE(TucanoDebug3DModule)
  NEED_MODULE(TucanoDebug3DSolidModule)
  NEED_MODULE(DngPhysModule)
  NEED_MODULE(ActionModule)
  NEED_MODULE(DaProfilerModule)
  NEED_MODULE(EcsUtilsModule)
  NEED_MODULE(StatsdModule)
  NEED_MODULE(AnimatedPhysModule)
  NEED_MODULE(SmokeOccluderModule)
  NEED_MODULE(RiDestrModule)
  NEED_MODULE(RendInstPhysModule)
  NEED_MODULE(DngUIModule)
  NEED_MODULE(ModuleDarg);
  NEED_MODULE(DngCameraModule)
  NEED_MODULE(PhysMatModule)
  NEED_MODULE(CapsuleApproximationModule)
  NEED_MODULE(EffectorDataModule)
  NEED_MODULE(TouchInputModule)
  NEED_MODULE(DaphysModule)
  NEED_MODULE(CameraShakerModule)
  NEED_MODULE(DngCameraShakerModule)
  NEED_MODULE(WebSocketModule)
  NEED_MODULE(Module_dasIMGUI)
  NEED_MODULE(Module_dasIMGUI_NODE_EDITOR)
  NEED_MODULE(TucanoImguiModule)
  NEED_MODULE(ForceFeedbackRumbleModule)
  NEED_MODULE(PropsRegistryModule)
  NEED_MODULE(NetPropsRegistryModule)
  NEED_MODULE(NetstatModule)
  NEED_MODULE(ClipmapDecalsModule)
  NEED_MODULE(ReplayModule)
  NEED_MODULE(VideoPlayer)
  NEED_MODULE(TucanoMaterials)
  NEED_MODULE(DngDacollModule)
  NEED_MODULE(DeferToActModule)
  NEED_MODULE(DaFgCoreModule)
  NEED_MODULE(ResourceSlotCoreModule)
  NEED_MODULE(SystemInfoModule)
  NEED_MODULE(AuthModule)
  NEED_MODULE(MatchingModule)
  NEED_MODULE(DngMatchingModule)
  NEED_MODULE(CompressionModule)
  NEED_MODULE(Module_StdDlg)
  NEED_MODULE(PerFrameStat)
  NEED_MODULE(BVHModule)
  das::pull_all_auto_registered_modules();
  extern void pull_game_das();
  pull_game_das();
}

void require_project_specific_debugger_modules() {}

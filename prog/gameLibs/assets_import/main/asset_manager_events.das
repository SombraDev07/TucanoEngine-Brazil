module asset_manager_events shared
require ecs
require AssetsImport

[cpp_event(broadcast)]
struct AssetAddedEvent
  asset : TucanoAsset const?

[cpp_event(broadcast)]
struct AssetChangedEvent
  asset : TucanoAsset const?

[cpp_event(broadcast)]
struct AssetRemovedEvent
  asset : TucanoAsset const?

[cpp_event(broadcast)]
struct InvalidateClipmap {}

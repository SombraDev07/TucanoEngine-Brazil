// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <debug/tuc_assert.h>

#include <assets/assetHlp.h>
namespace dabuildcache
{
bool invalidate_asset(const TucanoAsset &, bool) { G_ASSERT_RETURN(false, false); }
} // namespace dabuildcache

#include <assets/asset.h>
#include <util/tuc_string.h>
const char *TucanoAsset::getName() const { G_ASSERT_RETURN(false, nullptr); }
const char *TucanoAsset::getTypeStr() const { G_ASSERT_RETURN(false, nullptr); }
String TucanoAsset::getSrcFilePath() const { G_ASSERT_RETURN(false, {}); }

#include <assets/assetMgr.h>
TucanoAsset *TucanoAssetMgr::findAsset(const char *, int) const { G_ASSERT_RETURN(false, nullptr); }
TucanoAsset *TucanoAssetMgr::findAsset(const char *) const { G_ASSERT_RETURN(false, nullptr); }
Tab<int> TucanoAssetMgr::getFilteredAssets(dag::ConstSpan<int>, int) const { G_ASSERT_RETURN(false, {}); }

#include <libTools/dagFileRW/dagMatRemapUtil.h>
bool load_scene(const char *, DagData &, bool) { G_ASSERT_RETURN(false, false); }

#include "../main/assetStatus.h"
AssetLoadingStatus get_texture_status(const char *) { G_ASSERT_RETURN(false, AssetLoadingStatus::NotLoaded); }


const TucanoAssetMgr *get_asset_manager() { G_ASSERT_RETURN(false, nullptr); }
AssetLoadingStatus get_asset_status(TucanoAsset &, bool) { G_ASSERT_RETURN(false, AssetLoadingStatus::NotLoaded); }
#include "../main/assetManager.h"
void reload_animchar_resources(ecs::EntityId, bool, bool) { G_ASSERT(false); }

#include <assets/assetRefs.h>
const Tab<ITucanoAssetRefProvider::Ref> &get_asset_dependencies(TucanoAsset &)
{
  G_ASSERT(0);
  static Tab<ITucanoAssetRefProvider::Ref> refs;
  return refs;
}

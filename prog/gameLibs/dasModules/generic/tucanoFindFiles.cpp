// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <dasModules/aotTucanoFindFiles.h>

namespace bind_dascript
{

static char tucanoFindFiles_das[] =
#include "tucanoFindFiles.das.inl"
  ;

class TucanoFindFiles final : public das::Module
{
public:
  TucanoFindFiles() : das::Module("TucanoFindFiles")
  {
    das::ModuleLibrary lib(this);
    das::addExtern<DAS_BIND_FUN(das_find_files_in_folder)>(*this, lib, "find_files_in_folder", das::SideEffects::accessExternal,
      "bind_dascript::das_find_files_in_folder");
    das::addExtern<DAS_BIND_FUN(das_find_file_in_vromfs)>(*this, lib, "find_file_in_vromfs", das::SideEffects::accessExternal,
      "bind_dascript::das_find_file_in_vromfs");
    compileBuiltinModule("tucanoFindFiles.das", (unsigned char *)tucanoFindFiles_das, sizeof(tucanoFindFiles_das));
    verifyAotReady();
  }
  virtual das::ModuleAotType aotRequire(das::TextWriter &tw) const override
  {
    tw << "#include <dasModules/aotTucanoFindFiles.h>\n";
    return das::ModuleAotType::cpp;
  }
};
} // namespace bind_dascript
REGISTER_MODULE_IN_NAMESPACE(TucanoFindFiles, bind_dascript);

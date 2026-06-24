// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <dasModules/aotTucanoTime.h>

namespace bind_dascript
{

class TucanoTime final : public das::Module
{
public:
  TucanoTime() : das::Module("TucanoTime")
  {
    das::ModuleLibrary lib(this);
    das::addExtern<DAS_BIND_FUN(iso8601_parse_sec)>(*this, lib, "iso8601_parse_sec", das::SideEffects::none,
      "bind_dascript::iso8601_parse_sec");
    das::addExtern<DAS_BIND_FUN(iso8601_parse_msec)>(*this, lib, "iso8601_parse_msec", das::SideEffects::none,
      "bind_dascript::iso8601_parse_msec");
    das::addExtern<DAS_BIND_FUN(iso8601_format_msec)>(*this, lib, "iso8601_format_msec", das::SideEffects::none,
      "bind_dascript::iso8601_format_msec");
    das::addExtern<DAS_BIND_FUN(iso8601_format_sec)>(*this, lib, "iso8601_format_sec", das::SideEffects::none,
      "bind_dascript::iso8601_format_sec");
    das::addExtern<DAS_BIND_FUN(get_time_msec)>(*this, lib, "get_time_msec", das::SideEffects::modifyExternal, "get_time_msec");
    das::addExtern<DAS_BIND_FUN(ref_time_ticks)>(*this, lib, "ref_time_ticks", das::SideEffects::modifyExternal, "ref_time_ticks");
    das::addExtern<DAS_BIND_FUN(get_time_usec)>(*this, lib, "get_time_usec", das::SideEffects::modifyExternal, "get_time_usec");
    das::addExtern<DAS_BIND_FUN(get_local_time)>(*this, lib, "get_local_time", das::SideEffects::modifyExternal,
      "bind_dascript::get_local_time");
    verifyAotReady();
  }
  virtual das::ModuleAotType aotRequire(das::TextWriter &tw) const override
  {
    tw << "#include <dasModules/aotTucanoTime.h>\n";
    return das::ModuleAotType::cpp;
  }
};

} // namespace bind_dascript

REGISTER_MODULE_IN_NAMESPACE(TucanoTime, bind_dascript);
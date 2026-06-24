// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <util/tuc_globDef.h>
#include <ioSys/tuc_zstdIo.h>

void ZstdLoadFromMemCB::issueFatal() { G_ASSERT(0 && "restricted by design"); }
void ZstdSaveCB::issueFatal() { G_ASSERT(0 && "restricted by design"); }
void ZstdDecompressSaveCB::issueFatal() { G_ASSERT(0 && "restricted by design"); }

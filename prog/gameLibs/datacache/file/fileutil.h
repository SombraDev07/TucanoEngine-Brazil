// Copyright (C) Gaijin Games KFT.  All rights reserved.
#pragma once

#include <osApiWrappers/tuc_direct.h>
#include <generic/tuc_tab.h>

int find_files_recursive(const char *dir_path, Tab<alefind_t> &out_list, char tmpPath[TUCANO_MAX_PATH]);

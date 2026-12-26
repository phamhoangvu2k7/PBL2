#ifndef DONG_BO_PROFILE_H
#define DONG_BO_PROFILE_H

#include "AuthService.h"
#include "CenterService.h"

int dong_bo_ho_so(AuthService& auth, CenterService& center, int* outFailed = nullptr);

#endif

#ifndef _IMAGE_CONF_H_
#define _IMAGE_CONF_H_
//消除编译器警告
#ifdef __INTELLISENSE__
#define DRIVER_LETTER "A:"
#define IMAGE_PATH ""
#define GET_IMAGE_PATH(name) (DRIVER_LETTER IMAGE_PATH name)
#endif

#include "res_conf.h"

#define  DRIVER_LETTER  "A:"
#define GET_IMAGE_PATH(name) (DRIVER_LETTER IMAGE_PATH name)

#endif

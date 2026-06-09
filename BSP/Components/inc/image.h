/*
 * image.h
 *
 *  Created on: 31 ����. 2019 �.
 *      Author: tabur
 */

#ifndef IMAGE_H_
#define IMAGE_H_

#include <stdint.h>

typedef struct _tImage
{
  uint16_t 					xSize;
  uint16_t 					ySize;
  uint16_t 					bytesPerLine;
  uint8_t					bitsPerPixel;
  const unsigned char* 		pData;
} sImage;

#define GUI_BITMAP			sImage
#define GUI_CONST_STORAGE	const

extern GUI_CONST_STORAGE GUI_BITMAP bmHanoi;
extern GUI_CONST_STORAGE GUI_BITMAP bmHCM;
extern GUI_CONST_STORAGE GUI_BITMAP bmLondon;
extern GUI_CONST_STORAGE GUI_BITMAP bmMel;

extern GUI_CONST_STORAGE GUI_BITMAP bmSun;
extern GUI_CONST_STORAGE GUI_BITMAP bmRain;
extern GUI_CONST_STORAGE GUI_BITMAP bmSnow;
extern GUI_CONST_STORAGE GUI_BITMAP bmFoggy;
extern GUI_CONST_STORAGE GUI_BITMAP bmCloud;

#endif /* IMAGE_H_ */

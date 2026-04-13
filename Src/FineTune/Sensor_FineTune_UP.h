/* **************************************************************************
 File Name	: 	Sensor_FineTune.h
 Description	:	Image Fine-tune common header file
 Designer		:	Lee, Gyu Hong
 Date		:	22. 04. 19
 Copyright ⓒ DCOD  Co., Ltd. All Rights Reserved.
*************************************************************************** */

#if(model_Sens==SENS_IMX290)
#include "IMX290/Sensor_IMX290_UP.h"

#elif(model_Sens==SENS_IMX327)
#include "IMX327/Sensor_IMX327_UP.h"

#elif(model_Sens==SENS_IMX307)
#include "IMX307/Sensor_IMX307_UP.h"

#elif(model_Sens==SENS_IMX462)
#include "IMX462/Sensor_IMX462_UP.h"

#elif(model_Sens==SENS_IMX662)
#include "IMX662/Sensor_IMX662_UP.h"

#elif(model_Sens==SENS_GC2093)
#include "GC2093/Sensor_GC2093_UP.h"

#elif(model_Sens==SENS_SC200AI)
#include "SC200AI/Sensor_SC200AI_UP.h"

#elif(model_Sens==SENS_OS02H10)
#include "OS02H10/Sensor_OS02H10_UP.h"

#elif(model_Sens==SENS_AR0233)
#include "AR0233/Sensor_AR0233_UP.h"

#elif(model_Sens==SENS_IMX335)
#include "IMX335/Sensor_IMX335_UP.h"

#elif(model_Sens==SENS_IMX675)
#include "IMX675/Sensor_IMX675_UP.h"

#endif
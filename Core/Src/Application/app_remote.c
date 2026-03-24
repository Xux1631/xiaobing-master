/*
 *  Project      : Polaris Robot 
 *  
 *  FilePath     : app_remote.c
 *  Description  : This file contains Remote control function
 *  LastEditors  : Polaris
 *  Date         : 2023-01-23 03:44:37
 *  LastEditTime : 2024-01-09 14:59:08
 */


#include "app_remote.h"
#include "sys_const.h"
#include "alg_filter.h"
#include "periph_hotrc.h"
#include "module_platform.h"
#include "module_communicate.h"
#include "app_gimbal.h"
#include "module_chassis.h"

Remote_RemoteControlTypeDef Remote_remoteControlData;

/**
  * @brief          Remote task
  * @param          NULL
  * @retval         NULL
  */
void Remote_Task(void const * argument) {
 
    for(;;) {
        Remote_ControlCom();
        osDelay(1);
    }
}


/**
  * @brief      Remote Control Init
  * @param      NULL
  * @retval     NULL
  */
void Remote_RemotrControlInit() {
    Remote_RemoteControlTypeDef *control_data = Remote_GetControlDataPtr();
}


/**
  * @brief      Gets the pointer to the remote control data object
  * @param      NULL
  * @retval     Pointer to remote control data object
  */
Remote_RemoteControlTypeDef* Remote_GetControlDataPtr() {
    return &Remote_remoteControlData;
}


/**
* @brief      Remote control command
* @param      NULL
* @retval     NULL
*/
void Remote_ControlCom() {
    Remote_RemoteControlTypeDef *control_data = Remote_GetControlDataPtr();
    Remote_DataTypeDef *data = Remote_GetRemotePtr();
 
    control_data->pending = 1;

    switch (data->s[0]) {
        case Lever_up: {       //jiefa
      Remote_RemoteProcess();          
            break;
        }
        case Lever_middle: {
      Remote_RemoteProcessPlus();			//dianqiu  
            break;
        }
        case Lever_down: {    //chuanqiu
      Remote_NucProcess();   
            break;
        }
        default:
            break;
    }
    control_data->pending = 0;
}


/**
* @brief      Remote control process
* @param      NULL
* @retval     NULL
*/

void Remote_RemoteProcess() {
    Remote_DataTypeDef *data = Remote_GetRemotePtr();
    Platform_DataTypeDef *Platform = Platform_GetPlatformPtr();
	Gimbal_TypeDef *gimbal = Gimbal_GetPtr();
	
    switch (data->s[3]) {
        case Lever_up: {
			Platform_Set_ControlMode(Platform_Dianqiu);	
			Gimbal_StateSet(Gimbal_auto);
			Chassis_SetControlMode(Chassis_Remote);   
			Chassis_Set_Speed(Chassis_Run, data->ch[2]/800.0f * 3.0f,-data->ch[3]/800.0f * 3.0f,data->ch[0]/800.0f * 3.0f,50); 
				break;
        }
        case Lever_middle: {
						Platform_Set_ControlMode(Platform_Dianqiu);	
			//Gimbal_StateSet(Gimbal_auto);
			Chassis_SetControlMode(Chassis_Remote);   
			Chassis_Set_Speed(Chassis_Run, data->ch[2]/800.0f * 3.0f,-data->ch[3]/800.0f * 3.0f,data->ch[0]/800.0f * 3.0f,50); 
	    /* s[1] 手动击球：Lever_up = 击球，Lever_down = 停止 */
            if (data->s[1] == Lever_up) {
                Platform_Set_ControlMode(Platform_Jiefa);
                Platform_Jiefa_Cal(1.0f);
            } else {
                Platform_Set_ControlMode(Platform_Initpose);
            }
//			Platform_Set_ControlMode(Platform_Jiefa);
//			Chassis_SetControlMode(Chassis_Remote);   
//			Chassis_Set_Speed(Chassis_Run, data->ch[2]/800.0f * 3.0f,data->ch[3]/800.0f * 3.0f,-(data->ch[0]/800.0f * 3.0f),50);
//			Gimbal_StateSet(Gimbal_auto);
				break;
        }
        case Lever_down: {
	    Platform_Set_ControlMode(Platform_Dianqiu);	
			//Gimbal_StateSet(Gimbal_auto);
			Chassis_SetControlMode(Chassis_Remote);   
			Chassis_Set_Speed(Chassis_Run, data->ch[2]/800.0f * 3.0f,-data->ch[3]/800.0f * 3.0f,data->ch[0]/800.0f * 3.0f,50); 
	
				break;
        }
        default:
            break;
    }
}


/**
* @brief      Remote control process
* @param      NULL
* @retval     NULL
*/
void Remote_RemoteProcessPlus() {
    Remote_DataTypeDef *data = Remote_GetRemotePtr();
    Platform_DataTypeDef *Platform = Platform_GetPlatformPtr();
    
    switch (data->s[3]) {
        case Lever_up: {

//			Platform_Set_ControlMode(Platform_Chuanqiu);
//			Platform_Set_Target_Pos(0,0,data->remote.ch[1]*0.25/660.0f+0.15f,data->remote.ch[2]*30.0f/660.0f,0,data->remote.ch[3]*30.0f/660.0f);
        	Platform_Set_ControlMode(Platform_Initpose);								
			 //Chassis_SetControlMode(Chassis_Location); 	
			Chassis_SetControlMode(Chassis_Remote);   
			Chassis_Set_Speed(Chassis_Run, data->ch[2]/800.0f * 3.0f,-data->ch[3]/800.0f * 3.0f,(data->ch[0]/800.0f * 3.0f),3); 
					
				break;
        }
        case Lever_middle: {
           
			Platform_Set_ControlMode(Platform_Initpose);	
						
			Chassis_SetControlMode(Chassis_Remote);   
			Chassis_Set_Speed(Chassis_Stop, data->ch[2]/800.0f * 3.0f,-data->ch[3]/800.0f * 3.0f,(data->ch[0]/800.0f * 3.0f),100); 
			//Chassis_Set_Speed(Chassis_Stop,0,0,0,0);
			Gimbal_StateSet(Gimbal_remote);
				break;
        }
        case Lever_down: {
				
			Platform_Set_ControlMode(Platform_Stop);
			Chassis_SetControlMode(Chassis_Remote);
			Chassis_Set_Speed(Chassis_Stop,0,0,0,0);
			Gimbal_StateSet(Gimbal_Off);
			
				break;
        }
        default:
				break;
    }
}

void Remote_NucProcess() { //chuanqiu
	
    Remote_DataTypeDef *data = Remote_GetRemotePtr();
    Platform_DataTypeDef *Platform = Platform_GetPlatformPtr();
    
    switch (data->s[3]) {
        case Lever_up: {
			
	        Platform_Set_ControlMode(Platform_Chuanqiu);
			Platform_Set_Target_Pos(0,0,data->ch[1]*0.25/800.0f+0.25f,-18.0f+data->ch[2]*30.0f/800.0f,0,-data->ch[3]*30.0f/800.0f);
			Chassis_SetControlMode(Chassis_Lock);  												
			Chassis_Set_Speed(Chassis_Lock,0,0,0,0); 							
            break;
        }
        case Lever_middle: {
		    
			Chassis_SetControlMode(Chassis_Remote);   
			Chassis_Set_Speed(Chassis_Run, data->ch[2]/800.0f * 3.0f,-data->ch[3]/800.0f * 3.0f,(data->ch[0]/800.0f * 3.0f),50); 				
			Platform_Set_ControlMode(Platform_Test);	
			Platform_Set_Target_Pos(0,0,0.23f,-16.0f,0,0);
					
            break;
        }
        case Lever_down: {
         
			Platform_Set_ControlMode(Platform_Stop);		
			Chassis_Set_Speed(Chassis_Stop,0,0,0,0);
			Gimbal_StateSet(Gimbal_Off);
  				
			break;
        }
        default:
            break;
    }
}

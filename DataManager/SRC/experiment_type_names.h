/**
  ******************************************************************
  * @file    experiment_type_names.h
  * @author  Kamenika-Lab
  * @version 0.2
  * @date    first commit: 25.11.2021
  * @date    last update : 18.02.2022
  * @brief   K-Lab.Pro
  * @details header short names of experiment types
  ******************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2017-2021 ProgressGeo</center></h2>
  * All rights reserved
  *
  ******************************************************************
  */

#ifndef __EXPERIMENT_TYPE_NAMES_H__
#define __EXPERIMENT_TYPE_NAMES_H__

#define EXPERIMENT_TYPE_SHORTNAME_PRS3        "PRS3"
#define EXPERIMENT_TYPE_SHORTNAME_CMPRS       "CMPRS"
#define EXPERIMENT_TYPE_SHORTNAME_SHEAR       "SHEAR"
#define EXPERIMENT_TYPE_SHORTNAME_FROZENCMPRS "FROZENCMPRS"
#define EXPERIMENT_TYPE_SHORTNAME_SLUMP       "SLUMP"

#define EXPERIMENT_TYPE_SHORTNAME_ALL         "ALL"


#define EXPERIMENT_PARAM_SLUMP_h0_mm       "h0_mm"    // высота образца с природной влажностью (в мм)
#define EXPERIMENT_PARAM_SLUMP_hN_mm       "hN_mm"    // начальная высота образца (в мм)
#define EXPERIMENT_PARAM_SLUMP_dHe_mm      "dHe_mm"   // сжатие образца с природной влажностью при природном давлении (в мм)
#define EXPERIMENT_PARAM_SLUMP_Pset_kPa    "Pset_kPa" // заданное давление рЗ (kPa)
#define EXPERIMENT_PARAM_SLUMP_dHsl_mm     "dHsl_mm"  // дополнительное сжатие (просадка) грунта в результате замачивания (в мм)
#define EXPERIMENT_PARAM_SLUMP_Hapos_mm    "Hapos_mm" // высота образца грунта с природной влажностью при заданном давлении (в мм)
#define EXPERIMENT_PARAM_SLUMP_HsatP_mm    "HsatP_mm" // высота образца грунта после дополнительного сжатия (просадки) в результате замачивания (в мм)
#define EXPERIMENT_PARAM_SLUMP_beta        "beta"     // величина коэффициента Beta, учитывающего отсутствие поперечного расширения грунта в компрессионном приборе


#define PROCESS_TYPE_SHORTNAME_PRS3        "PRS3"
#define PROCESS_TYPE_SHORTNAME_PRS3_FCE    "PRS3_FCE"
#define PROCESS_TYPE_SHORTNAME_PRS3_FC     "PRS3_FC"
#define PROCESS_TYPE_SHORTNAME_PRS3_E      "PRS3_E"
#define PROCESS_TYPE_SHORTNAME_PRS3_CU     "PRS3_CU"
#define PROCESS_TYPE_SHORTNAME_CMPRS       "CMPRS"
#define PROCESS_TYPE_SHORTNAME_SHEAR       "SHEAR"
#define PROCESS_TYPE_SHORTNAME_FROZENCMPRS "FROZENCMPRS"
#define PROCESS_TYPE_SHORTNAME_SLUMP       "SLUMP"

#define PROCESS_TYPE_SHORTNAME_ALL         "ALL"


#define PROCESS_VALUES_SLUMP_EpsylonSl_d_ed "EpsylonSl_d_ed"
#define PROCESS_VALUES_SLUMP_Psl_kPa        "Psl_kPa"
#define PROCESS_VALUES_SLUMP_EpsylonSW_d_ed "EpsylonSW_d_ed"
#define PROCESS_VALUES_SLUMP_Wsl_d_ed       "Wsl_d_ed"
#define PROCESS_VALUES_SLUMP_H0_mm          "H0_mm"
#define PROCESS_VALUES_SLUMP_deltaHsl_mm    "deltaHsl_mm"
#define PROCESS_VALUES_SLUMP_Pset_kPa       "Pset_kPa"
#define PROCESS_VALUES_SLUMP_Scheme         "Scheme"


#define PROCESS_VALUES_SLUMP_PI_1           "PI_1" 
#define PROCESS_VALUES_SLUMP_PI             "PI" 
#define PROCESS_VALUES_SLUMP_EPSYLON_I      "EPSYLON_I"
#define PROCESS_VALUES_SLUMP_EPSYLON_I_1    "EPSYLON_I_1"
#define PROCESS_VALUES_SLUMP_DELTA_H_I      "DELTA_H_I"
#define PROCESS_VALUES_SLUMP_DELTA_H_I_1    "DELTA_H_I_1"

#define PROCESS_VALUES_SLUMP_E_0            "E_0"
#define PROCESS_VALUES_SLUMP_K_PORIST       "K_PORIST"
#define PROCESS_VALUES_SLUMP_BETA           "BETA"


#endif /*__EXPERIMENT_TYPE_NAMES_H__*/

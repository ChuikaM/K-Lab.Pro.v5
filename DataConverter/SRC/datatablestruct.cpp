/**
  ******************************************************************
  * @file    datatablestruct.cpp
  * @author  ProgressGeo
  * @version 0.2
  * @date    first commit: 30.07.2018
  * @date    last update : 24.11.2021
  * @brief   LigaProc
  * @details data types functions implementation
  ******************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2017-2021 ProgressGeo</center></h2>
  * All rights reserved
  *
  ******************************************************************
  */

#include "datatablestruct.h"
#include "experiment_type_names.h"

const QStringList Soil::m_soilNames = {
    QObject::tr("Другой"),
    QObject::tr("Глина"),
    QObject::tr("Суглинок"),
    QObject::tr("Супесь"),
    QObject::tr("Ил"),
    QObject::tr("Сапропель"),
    QObject::tr("Торф"),
    QObject::tr("Пески"),
    QObject::tr("Крупнообломочные породы"),
    QObject::tr("Гранит"),
    QObject::tr("Кварцит"),
    QObject::tr("Мрамор"),
    QObject::tr("Базальт"),
    QObject::tr("Песчаник"),
    QObject::tr("Туф"),
    QObject::tr("Известняк"),
    QObject::tr("Гипс"),
    QObject::tr("Сланцы"),
};

const QList<Soil::TypeData> Soil::m_soilTypes = {
    {.TypeID = 0,  .SomeParam1 = 0.0, .SomeParam2 = 0.0},
    {.TypeID = 17, .SomeParam1 = 0.0, .SomeParam2 = 0.0},
    {.TypeID = 1,  .SomeParam1 = 0.0, .SomeParam2 = 0.0},
    {.TypeID = 2,  .SomeParam1 = 0.0, .SomeParam2 = 0.0},
    {.TypeID = 3,  .SomeParam1 = 0.0, .SomeParam2 = 0.0},
    {.TypeID = 4,  .SomeParam1 = 0.0, .SomeParam2 = 0.0},
    {.TypeID = 5,  .SomeParam1 = 0.0, .SomeParam2 = 0.0},
    {.TypeID = 6,  .SomeParam1 = 0.0, .SomeParam2 = 0.0},
    {.TypeID = 7,  .SomeParam1 = 0.0, .SomeParam2 = 0.0},
    {.TypeID = 8,  .SomeParam1 = 0.0, .SomeParam2 = 0.0},
    {.TypeID = 9,  .SomeParam1 = 0.0, .SomeParam2 = 0.0},
    {.TypeID = 10, .SomeParam1 = 0.0, .SomeParam2 = 0.0},
    {.TypeID = 11, .SomeParam1 = 0.0, .SomeParam2 = 0.0},
    {.TypeID = 12, .SomeParam1 = 0.0, .SomeParam2 = 0.0},
    {.TypeID = 13, .SomeParam1 = 0.0, .SomeParam2 = 0.0},
    {.TypeID = 14, .SomeParam1 = 0.0, .SomeParam2 = 0.0},
    {.TypeID = 15, .SomeParam1 = 0.0, .SomeParam2 = 0.0},
    {.TypeID = 16, .SomeParam1 = 0.0, .SomeParam2 = 0.0},
};

bool TDBTableRecordObrazec :: PRS3_IS_EXPERIMENT_DATA   () const
{
    if (pEXPERIMENT_DATA_PRS3 == 0) return false;
    if (pEXPERIMENT_DATA_PRS3->CDATA.OBRAZEC_DATA.ID != this->ID) return false;
    return true;
}
bool TDBTableRecordObrazec :: CMPRS_IS_EXPERIMENT_DATA  () const
{
    if (pEXPERIMENT_DATA_CMPRS == 0) return false;
    if (pEXPERIMENT_DATA_CMPRS->CDATA.OBRAZEC_DATA.ID != this->ID) return false;
    return true;
}
bool TDBTableRecordObrazec :: SHEAR_IS_EXPERIMENT_DATA  () const
{
    if (pEXPERIMENT_DATA_SHEAR == 0) return false;
    if (pEXPERIMENT_DATA_SHEAR->CDATA.OBRAZEC_DATA.ID != this->ID) return false;
    return true;
}
bool TDBTableRecordObrazec :: FROZENCMPRS_IS_EXPERIMENT_DATA  () const
{
    if (pEXPERIMENT_DATA_FROZENCMPRS == 0) return false;
    if (pEXPERIMENT_DATA_FROZENCMPRS->CDATA.OBRAZEC_DATA.ID != this->ID) return false;
    return true;
}
#ifdef __DELETED_FRAGMENT__
bool TDBTableRecordObrazec :: SLUMP_IS_EXPERIMENT_DATA  () const
{
//  if (pEXPERIMENT_DATA_SLUMP == 0) return false;
//  if (pEXPERIMENT_DATA_SLUMP->CDATA.OBRAZEC_DATA.ID != this->ID) return false;
//  return true;
    return IS_EXPERIMENT_DATA_ByType (EXPERIMENT_TYPE_SHORTNAME_SLUMP);
}
#endif /*__DELETED_FRAGMENT__*/
bool TDBTableRecordObrazec :: IS_EXPERIMENT_DATA_ByType (QString aExperimentTypeName) const
{
    if (!pEXPERIMENT_DATA.HasProperty (aExperimentTypeName)) return false;
    TDBTableExperimentMetaData_Universal *p = pEXPERIMENT_DATA.GetVal (aExperimentTypeName);
    if (p == 0) return false;
    if (p->CDATA.OBRAZEC_DATA.ID != this->ID) return false;
    return true;
}
bool TDBTableRecordObrazec :: IS_EXPERIMENT_DATA_AnyType () const
{
    for (int i=0; i<pEXPERIMENT_DATA.Count(); i++)
    {
        TDBTableExperimentMetaData_Universal *p = 0;
        QString name, description, unit_name;
        bool get_result = false;
        get_result = pEXPERIMENT_DATA.Get (i, name, p, description, unit_name);

        if (!get_result) continue;
        else if (p == 0) continue;
        else if (p->CDATA.OBRAZEC_DATA.ID != this->ID) continue;
        else            return true;
    }
    return false;
}

void TDBTableRecordObrazec :: ClearExperimentDataElements ()
{
    if (pEXPERIMENT_DATA_PRS3        != ((TDBTableExperimentMetaData_Prs3        *) 0)) delete pEXPERIMENT_DATA_PRS3       ;
    if (pEXPERIMENT_DATA_SHEAR       != ((TDBTableExperimentMetaData_Shear       *) 0)) delete pEXPERIMENT_DATA_SHEAR      ;
    if (pEXPERIMENT_DATA_CMPRS       != ((TDBTableExperimentMetaData_Cmprs       *) 0)) delete pEXPERIMENT_DATA_CMPRS      ;
    if (pEXPERIMENT_DATA_FROZENCMPRS != ((TDBTableExperimentMetaData_FrozenCmprs *) 0)) delete pEXPERIMENT_DATA_FROZENCMPRS;
//  if (pEXPERIMENT_DATA_SLUMP       != ((TDBTableExperimentMetaData_Slump       *) 0)) delete pEXPERIMENT_DATA_SLUMP      ;

    pEXPERIMENT_DATA_PRS3        = (TDBTableExperimentMetaData_Prs3        *) 0;
    pEXPERIMENT_DATA_SHEAR       = (TDBTableExperimentMetaData_Shear       *) 0;
    pEXPERIMENT_DATA_CMPRS       = (TDBTableExperimentMetaData_Cmprs       *) 0;
    pEXPERIMENT_DATA_FROZENCMPRS = (TDBTableExperimentMetaData_FrozenCmprs *) 0;
//  pEXPERIMENT_DATA_SLUMP       = (TDBTableExperimentMetaData_Slump       *) 0;

    for (int i=0; i<pEXPERIMENT_DATA.Count (); i++)
    {
        TDBTableExperimentMetaData_Universal *p = 0;
        QString name, description, unit_name;
        pEXPERIMENT_DATA.Get (i, name, p, description, unit_name);
        if (p != (TDBTableExperimentMetaData_Universal *) 0) delete p;
        p = (TDBTableExperimentMetaData_Universal *) 0;
    }
    pEXPERIMENT_DATA.Clear ();

    return;
}


QString TDBTableProcess_Cmprs :: EXTRA_PROPERTY_EoedK            = QString ("E_OED_K"           );
QString TDBTableProcess_Cmprs :: EXTRA_PROPERTY_EoedK_P1_Epsylon = QString ("E_OED_K_P1_EPSYLON");
QString TDBTableProcess_Cmprs :: EXTRA_PROPERTY_EoedK_P1_Sigma   = QString ("E_OED_K_P1_SIGMA"  );
QString TDBTableProcess_Cmprs :: EXTRA_PROPERTY_EoedK_P2_Epsylon = QString ("E_OED_K_P2_EPSYLON");
QString TDBTableProcess_Cmprs :: EXTRA_PROPERTY_EoedK_P2_Sigma   = QString ("E_OED_K_P2_SIGMA"  );
QString TDBTableProcess_Cmprs :: EXTRA_PROPERTY_EoedK_SigmaZG    = QString ("E_OED_K_SIGMA_ZG"  );
QString TDBTableProcess_Cmprs :: EXTRA_PROPERTY_EoedK_EpsylonZG  = QString ("E_OED_K_EPSYLON_ZG");
QString TDBTableProcess_Cmprs :: EXTRA_PROPERTY_EoedK_EpsylonA   = QString ("E_OED_K_EPSYLON_A" );

QString TDBTableProcess_Cmprs :: EXTRA_PROPERTY_ApproxType       = QString ("APPROX_TYPE");


double TDBAllProcessOfProba :: Get_COMBINED_PRS3_C          () const {/*MakeCombinedPrs3Proc ();*/ return process_combined_prs3.C       ;}
double TDBAllProcessOfProba :: Get_COMBINED_PRS3_FI         () const {/*MakeCombinedPrs3Proc ();*/ return process_combined_prs3.Fi      ;}
//double TDBAllProcessOfProba :: Get_COMBINED_PRS3_E_TANGENT  () const {/*MakeCombinedPrs3Proc ();*/ return process_combined_prs3.Etangent;}
//double TDBAllProcessOfProba :: Get_COMBINED_PRS3_E50        () const {/*MakeCombinedPrs3Proc ();*/ return process_combined_prs3.E50     ;}
double TDBAllProcessOfProba :: Get_COMBINED_PRS3_E_TANGENT  () const {/*MakeCombinedPrs3Proc ();*/ return process_combined_prs3.Get_Etangent();}
double TDBAllProcessOfProba :: Get_COMBINED_PRS3_E50        () const {/*MakeCombinedPrs3Proc ();*/ return process_combined_prs3.Get_E50     ();}
double TDBAllProcessOfProba :: Get_COMBINED_PRS3_E_UR       () const {/*MakeCombinedPrs3Proc ();*/ return process_combined_prs3.Eur     ;}
double TDBAllProcessOfProba :: Get_COMBINED_PRS3_CU         () const {/*MakeCombinedPrs3Proc ();*/ return process_combined_prs3.Cu      ;}
double TDBAllProcessOfProba :: Get_COMBINED_PRS3_PUASSON    () const {/*MakeCombinedPrs3Proc ();*/ return process_combined_prs3.Puasson ;}
double TDBAllProcessOfProba :: Get_COMBINED_PRS3_DILATAN    () const {/*MakeCombinedPrs3Proc ();*/ return process_combined_prs3.Dilatan ;}

bool TDBAllProcessOfProba :: HasValue_COMBINED_PRS3_C          () const {/*MakeCombinedPrs3Proc ();*/ return TVoidValueWork::HasValue (process_combined_prs3.C       );}
bool TDBAllProcessOfProba :: HasValue_COMBINED_PRS3_FI         () const {/*MakeCombinedPrs3Proc ();*/ return TVoidValueWork::HasValue (process_combined_prs3.Fi      );}
//bool TDBAllProcessOfProba :: HasValue_COMBINED_PRS3_E_TANGENT  () const {/*MakeCombinedPrs3Proc ();*/ return TVoidValueWork::HasValue (process_combined_prs3.Etangent);}
//bool TDBAllProcessOfProba :: HasValue_COMBINED_PRS3_E50        () const {/*MakeCombinedPrs3Proc ();*/ return TVoidValueWork::HasValue (process_combined_prs3.E50     );}
bool TDBAllProcessOfProba :: HasValue_COMBINED_PRS3_E_TANGENT  () const {/*MakeCombinedPrs3Proc ();*/ return TVoidValueWork::HasValue (process_combined_prs3.Get_Etangent());}
bool TDBAllProcessOfProba :: HasValue_COMBINED_PRS3_E50        () const {/*MakeCombinedPrs3Proc ();*/ return TVoidValueWork::HasValue (process_combined_prs3.Get_E50     ());}
bool TDBAllProcessOfProba :: HasValue_COMBINED_PRS3_E_UR       () const {/*MakeCombinedPrs3Proc ();*/ return TVoidValueWork::HasValue (process_combined_prs3.Eur     );}
bool TDBAllProcessOfProba :: HasValue_COMBINED_PRS3_CU         () const {/*MakeCombinedPrs3Proc ();*/ return TVoidValueWork::HasValue (process_combined_prs3.Cu      );}
bool TDBAllProcessOfProba :: HasValue_COMBINED_PRS3_PUASSON    () const {/*MakeCombinedPrs3Proc ();*/ return TVoidValueWork::HasValue (process_combined_prs3.Puasson );}
bool TDBAllProcessOfProba :: HasValue_COMBINED_PRS3_DILATAN    () const {/*MakeCombinedPrs3Proc ();*/ return TVoidValueWork::HasValue (process_combined_prs3.Dilatan );}

TDBTableProcess_Prs3 TDBAllProcessOfProba :: GetProcess_Combined_PRS3 () const {/*MakeCombinedPrs3Proc ();*/    return process_combined_prs3;}

void TDBAllProcessOfProba :: MakeCombinedPrs3Proc ()
{
    process_combined_prs3.ClearFull ();
    ProcUsedInCombined_Fi_C = usedprocNONE;
    ProcUsedInCombined_E    = usedprocNONE;
    ProcUsedInCombined_E50  = usedprocNONE;
    ProcUsedInCombined_Cu   = usedprocNONE;

    // -- выбор обработки для представления значений Fi и C --

    if (false);

    else if (HasValue_PRS3_C () || HasValue_PRS3_FI ()) // 1-ый приоритет - общая обработка трёхосного сжатия
    {
        ProcUsedInCombined_Fi_C = usedprocPRS3;
        process_combined_prs3.Fi = process_prs3.Fi;
        process_combined_prs3.C  = process_prs3.C ;
        process_combined_prs3.USED_EXP_FC01 = process_prs3.USED_EXP_FC01;
        process_combined_prs3.USED_EXP_FC02 = process_prs3.USED_EXP_FC02;
        process_combined_prs3.USED_EXP_FC03 = process_prs3.USED_EXP_FC03;
        process_combined_prs3.USED_EXP_FC04 = process_prs3.USED_EXP_FC04;
        process_combined_prs3.USED_EXP_FC05 = process_prs3.USED_EXP_FC05;
        process_combined_prs3.USED_EXP_FC06 = process_prs3.USED_EXP_FC06;
        process_combined_prs3.USED_EXP_FC07 = process_prs3.USED_EXP_FC07;
        process_combined_prs3.USED_EXP_FC08 = process_prs3.USED_EXP_FC08;
        process_combined_prs3.USED_EXP_FC09 = process_prs3.USED_EXP_FC09;
        process_combined_prs3.USED_EXP_FC10 = process_prs3.USED_EXP_FC10;
    }
    else if (HasValue_PRS3_FCE_C () || HasValue_PRS3_FCE_FI ()) // 2-ой приоритет - обработка трёхосного сжатия FCE
    {
        ProcUsedInCombined_Fi_C = usedprocPRS3_FCE;
        process_combined_prs3.Fi = process_prs3_fce.Fi;
        process_combined_prs3.C  = process_prs3_fce.C ;
        process_combined_prs3.USED_EXP_FC01 = process_prs3_fce.USED_EXP_FC01;
        process_combined_prs3.USED_EXP_FC02 = process_prs3_fce.USED_EXP_FC02;
        process_combined_prs3.USED_EXP_FC03 = process_prs3_fce.USED_EXP_FC03;
        process_combined_prs3.USED_EXP_FC04 = process_prs3_fce.USED_EXP_FC04;
        process_combined_prs3.USED_EXP_FC05 = process_prs3_fce.USED_EXP_FC05;
        process_combined_prs3.USED_EXP_FC06 = process_prs3_fce.USED_EXP_FC06;
        process_combined_prs3.USED_EXP_FC07 = process_prs3_fce.USED_EXP_FC07;
        process_combined_prs3.USED_EXP_FC08 = process_prs3_fce.USED_EXP_FC08;
        process_combined_prs3.USED_EXP_FC09 = process_prs3_fce.USED_EXP_FC09;
        process_combined_prs3.USED_EXP_FC10 = process_prs3_fce.USED_EXP_FC10;
    }
    else if (HasValue_PRS3_FC_C () || HasValue_PRS3_FC_FI ()) // 3-ий приоритет - обработка трёхосного сжатия FC
    {
        ProcUsedInCombined_Fi_C = usedprocPRS3_FC ;
        process_combined_prs3.Fi = process_prs3_fc.Fi;
        process_combined_prs3.C  = process_prs3_fc.C ;
        process_combined_prs3.USED_EXP_FC01 = process_prs3_fc.USED_EXP_FC01;
        process_combined_prs3.USED_EXP_FC02 = process_prs3_fc.USED_EXP_FC02;
        process_combined_prs3.USED_EXP_FC03 = process_prs3_fc.USED_EXP_FC03;
        process_combined_prs3.USED_EXP_FC04 = process_prs3_fc.USED_EXP_FC04;
        process_combined_prs3.USED_EXP_FC05 = process_prs3_fc.USED_EXP_FC05;
        process_combined_prs3.USED_EXP_FC06 = process_prs3_fc.USED_EXP_FC06;
        process_combined_prs3.USED_EXP_FC07 = process_prs3_fc.USED_EXP_FC07;
        process_combined_prs3.USED_EXP_FC08 = process_prs3_fc.USED_EXP_FC08;
        process_combined_prs3.USED_EXP_FC09 = process_prs3_fc.USED_EXP_FC09;
        process_combined_prs3.USED_EXP_FC10 = process_prs3_fc.USED_EXP_FC10;
    }

    // -- выбор обработки для представления значений E (tangent) --

    if (false);

    else if (HasValue_PRS3_E_TANGENT ()) // 1-ый приоритет - общая обработка трёхосного сжатия
    {
        ProcUsedInCombined_E = usedprocPRS3;
        process_combined_prs3.Set_Etangent (process_prs3.Get_Etangent ());
        process_combined_prs3.USED_EXP_ETANGENT.ExpID = process_prs3.USED_EXP_ETANGENT.ExpID;
    }
    else if (HasValue_PRS3_FCE_E ()) // 2-ой приоритет - обработка трёхосного сжатия FCE
    {
        ProcUsedInCombined_E = usedprocPRS3_FCE;
        process_combined_prs3.Set_Etangent (Get_PRS3_FCE_E ());
        process_combined_prs3.USED_EXP_ETANGENT.ExpID = process_prs3_fce.USED_EXP_ETANGENT.ExpID;
    }
    else if (HasValue_PRS3_E_E ()) // 3-ий приоритет - обработка трёхосного сжатия E
    {
        ProcUsedInCombined_E = usedprocPRS3_E;
        process_combined_prs3.Set_Etangent (Get_PRS3_E_E ());
        process_combined_prs3.USED_EXP_ETANGENT.ExpID = process_prs3_e.USED_EXP_ETANGENT.ExpID;
    }

    // -- выбор обработки для представления значений E50 --

    if (false);

    else if (HasValue_PRS3_E50 ()) // 1-ый приоритет - общая обработка трёхосного сжатия
    {
        ProcUsedInCombined_E50 = usedprocPRS3;
//      process_combined_prs3.E50 = process_prs3.E50;
        process_combined_prs3.Set_E50 (process_prs3.Get_E50());
        process_combined_prs3.USED_EXP_E50.ExpID = process_prs3.USED_EXP_E50.ExpID;
    }
    else if (HasValue_PRS3_FCE_E50 ()) // 2-ой приоритет - обработка трёхосного сжатия FCE
    {
        ProcUsedInCombined_E50 = usedprocPRS3_FCE;
//      process_combined_prs3.E50 = Get_PRS3_FCE_E50 ();
        process_combined_prs3.Set_E50 (Get_PRS3_FCE_E50 ());
        process_combined_prs3.USED_EXP_E50.ExpID = process_prs3_fce.USED_EXP_E50.ExpID;
    }
    else if (HasValue_PRS3_E_E50 ()) // 3-ий приоритет - обработка трёхосного сжатия E
    {
        ProcUsedInCombined_E50 = usedprocPRS3_E;
//      process_combined_prs3.E50 = Get_PRS3_E_E50 ();
        process_combined_prs3.Set_E50 (Get_PRS3_E_E50 ());
        process_combined_prs3.USED_EXP_E50.ExpID = process_prs3_e.USED_EXP_E50.ExpID;
    }

    // -- выбор обработки для представления значений Eur --

    if (false);

    else if (HasValue_PRS3_E_UR ()) // 1-ый приоритет - общая обработка трёхосного сжатия
    {
//      ProcUsedInCombined_Eur = usedprocPRS3;
        process_combined_prs3.Eur = process_prs3.Eur;
        process_combined_prs3.USED_EXP_EUR.ExpID = process_prs3.USED_EXP_EUR.ExpID;
    }

    // -- выбор обработки для представления значений Cu --

    if (false);

    else if (HasValue_PRS3_CU ()) // 1-ый приоритет - общая обработка трёхосного сжатия
    {
        ProcUsedInCombined_Cu = usedprocPRS3;
        process_combined_prs3.Cu = process_prs3.Cu;
        process_combined_prs3.USED_EXP_CU.ExpID = process_prs3.USED_EXP_CU.ExpID;
    }
    else if (HasValue_PRS3_CU_Old ()) // 2-ой приоритет - обработка трёхосного сжатия Cu
    {
        ProcUsedInCombined_Cu = usedprocPRS3_CU;
        process_combined_prs3.Cu = Get_PRS3_Cu_Old ();
        process_combined_prs3.USED_EXP_CU.ExpID = process_prs3_cu.USED_EXP_CU.ExpID;
    }

    // -- выбор обработки для представления значений Puasson --

    if (false);

    else if (HasValue_PRS3_PUASSON ()) // 1-ый приоритет - общая обработка трёхосного сжатия
    {
//      ProcUsedInCombined_Puasson = usedprocPRS3;
        process_combined_prs3.Puasson = process_prs3.Puasson;
        process_combined_prs3.USED_EXP_PUASSON.ExpID = process_prs3.USED_EXP_PUASSON.ExpID;
    }

    // -- выбор обработки для представления значений Dilatan --

    if (false);

    else if (HasValue_PRS3_DILATAN ()) // 1-ый приоритет - общая обработка трёхосного сжатия
    {
//      ProcUsedInCombined_Dilatan = usedprocPRS3;
        process_combined_prs3.Dilatan = process_prs3.Dilatan;
        process_combined_prs3.USED_EXP_DILATAN.ExpID = process_prs3.USED_EXP_DILATAN.ExpID;
    }

}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
bool TDBAllProcessOfProba :: IsProcess_ByParamName (QString argParamName) const
{
    TDBTableProcess_Prs3 process_prs3 = GetProcess_PRS3_ByParamName  (argParamName);
    if (process_prs3.ID > 0) return true ;

    TDBTableProcess_Cmprs process_cmprs = GetProcess_CMPRS_ByParamName  (argParamName);
    if (process_cmprs.ID > 0) return true ;

    TDBTableProcess_Shear process_shear = GetProcess_SHEAR_ByParamName  (argParamName);
    if (process_shear.ID > 0) return true ;

    TDBTableProcess_FrozenCmprs process_frozencmprs = GetProcess_FROZENCMPRS_ByParamName  (argParamName);
    if (process_frozencmprs.ID > 0) return true ;

//  TDBTableProcess_Slump process_slump = GetProcess_SLUMP_ByParamName  (argParamName);
    TDBTableProcess_Universal process_slump = GetProcess_SLUMP_ByParamName  (argParamName);
    if (process_slump.ID > 0) return true ;

    else                return false;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
bool TDBAllProcessOfProba :: IsReport_ByParamName (QString argParamName) const
{
    QString report_file_name = "";

    TDBTableProcess_Prs3 process_prs3 = GetProcess_PRS3_ByParamName  (argParamName);
    if (process_prs3.ID > 0) report_file_name = process_prs3.ReportFileName;

    TDBTableProcess_Cmprs process_cmprs = GetProcess_CMPRS_ByParamName  (argParamName);
    if (process_cmprs.ID > 0) report_file_name = process_cmprs.ReportFileName;

    TDBTableProcess_Shear process_shear = GetProcess_SHEAR_ByParamName  (argParamName);
    if (process_shear.ID > 0) report_file_name = process_shear.ReportFileName;

    TDBTableProcess_FrozenCmprs process_frozencmprs = GetProcess_FROZENCMPRS_ByParamName  (argParamName);
    if (process_frozencmprs.ID > 0) report_file_name = process_frozencmprs.ReportFileName;

//  TDBTableProcess_Slump process_slump = GetProcess_SLUMP_ByParamName  (argParamName);
    TDBTableProcess_Universal process_slump = GetProcess_SLUMP_ByParamName  (argParamName);
    if (process_slump.ID > 0) report_file_name = process_slump.ReportFileName;

    if ((report_file_name.isEmpty ()) || (report_file_name == "")) return false;
    else                                                           return true ;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
TDBTableProcess_Prs3 TDBAllProcessOfProba :: GetProcess_PRS3_ByParamName  (QString argParamName) const
{
    TDBTableProcess_Prs3 void_process;

    if (0);

    else if (argParamName == PARAM_SHORT_NAME_PRS3_FCE_FI   ) return GetProcess_PRS3_FCE ();
    else if (argParamName == PARAM_SHORT_NAME_PRS3_FCE_C    ) return GetProcess_PRS3_FCE ();
    else if (argParamName == PARAM_SHORT_NAME_PRS3_FCE_E_E50) return GetProcess_PRS3_FCE ();

    else if (argParamName == PARAM_SHORT_NAME_PRS3_FC_FI    ) return GetProcess_PRS3_FC  ();
    else if (argParamName == PARAM_SHORT_NAME_PRS3_FC_C     ) return GetProcess_PRS3_FC  ();
    else if (argParamName == PARAM_SHORT_NAME_PRS3_FC_E_E50 ) return GetProcess_PRS3_FC  ();

    else if (argParamName == PARAM_SHORT_NAME_PRS3_E_FI     ) return GetProcess_PRS3_E   ();
    else if (argParamName == PARAM_SHORT_NAME_PRS3_E_C      ) return GetProcess_PRS3_E   ();
    else if (argParamName == PARAM_SHORT_NAME_PRS3_E_E_E50  ) return GetProcess_PRS3_E   ();

    else if (argParamName == PARAM_SHORT_NAME_PRS3_CU_Old   ) return GetProcess_PRS3_CU  ();

    else if (argParamName == PARAM_SHORT_NAME_PRS3_FI       ) return GetProcess_PRS3     ();
    else if (argParamName == PARAM_SHORT_NAME_PRS3_C        ) return GetProcess_PRS3     ();
    else if (argParamName == PARAM_SHORT_NAME_PRS3_E        ) return GetProcess_PRS3     ();
    else if (argParamName == PARAM_SHORT_NAME_PRS3_E50      ) return GetProcess_PRS3     ();
    else if (argParamName == PARAM_SHORT_NAME_PRS3_EUR      ) return GetProcess_PRS3     ();
    else if (argParamName == PARAM_SHORT_NAME_PRS3_CU       ) return GetProcess_PRS3     ();
    else if (argParamName == PARAM_SHORT_NAME_PRS3_PUASSON  ) return GetProcess_PRS3     ();
    else if (argParamName == PARAM_SHORT_NAME_PRS3_DILATAN  ) return GetProcess_PRS3     ();

    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_FI     ) return GetProcess_PRS3_FromCombined (argParamName);
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_C      ) return GetProcess_PRS3_FromCombined (argParamName);
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_E      ) return GetProcess_PRS3_FromCombined (argParamName);
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_E50    ) return GetProcess_PRS3_FromCombined (argParamName);
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_EUR    ) return GetProcess_PRS3_FromCombined (argParamName);
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_CU     ) return GetProcess_PRS3_FromCombined (argParamName);
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_PUASSON) return GetProcess_PRS3 ();
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_DILATAN) return GetProcess_PRS3 ();

    else return void_process;
}

TDBTableProcess_Cmprs TDBAllProcessOfProba :: GetProcess_CMPRS_ByParamName  (QString argParamName) const
{
    TDBTableProcess_Cmprs void_process;

    if (0);

    else if (argParamName == PARAM_SHORT_NAME_CMPRS_EK     ) return GetProcess_CMPRS ();
    else if (argParamName == PARAM_SHORT_NAME_CMPRS_EOED   ) return GetProcess_CMPRS ();
    else if (argParamName == PARAM_SHORT_NAME_CMPRS_EOEDREF) return GetProcess_CMPRS ();
    else if (argParamName == PARAM_SHORT_NAME_CMPRS_M      ) return GetProcess_CMPRS ();

    else return void_process;
}

TDBTableProcess_Shear TDBAllProcessOfProba :: GetProcess_SHEAR_ByParamName  (QString argParamName) const
{
    TDBTableProcess_Shear void_process;

    if (0);

    else if (argParamName == PARAM_SHORT_NAME_SHEAR_FI) return GetProcess_SHEAR ();
    else if (argParamName == PARAM_SHORT_NAME_SHEAR_C ) return GetProcess_SHEAR ();

    else return void_process;
}

TDBTableProcess_FrozenCmprs TDBAllProcessOfProba :: GetProcess_FROZENCMPRS_ByParamName  (QString argParamName) const
{
    TDBTableProcess_FrozenCmprs void_process;

    if (0);

    else if (argParamName == PARAM_SHORT_NAME_FROZENCMPRS_EF     ) return GetProcess_FROZENCMPRS ();
    else if (argParamName == PARAM_SHORT_NAME_FROZENCMPRS_MF     ) return GetProcess_FROZENCMPRS ();
    else if (argParamName == PARAM_SHORT_NAME_FROZENCMPRS_KPORIST) return GetProcess_FROZENCMPRS ();
    else if (argParamName == PARAM_SHORT_NAME_FROZENCMPRS_ATH    ) return GetProcess_FROZENCMPRS ();
    else if (argParamName == PARAM_SHORT_NAME_FROZENCMPRS_MTH    ) return GetProcess_FROZENCMPRS ();

    // Так как для данного типа экспериментов существуют варианты, где не рассчитываются
    // какие-то отдельные числа, а только наборы значений (это происходит при компрессионном
    // сжатии мерзлых грунтов без оттаивания и без выбора интервала), то возвращаем обработку даже для запроса
    // без имени параметра
    else if (argParamName == ""                                  ) return GetProcess_FROZENCMPRS ();

    else return void_process;
}

//TDBTableProcess_Slump TDBAllProcessOfProba :: GetProcess_SLUMP_ByParamName  (QString argParamName) const
TDBTableProcess_Universal TDBAllProcessOfProba :: GetProcess_SLUMP_ByParamName  (QString argParamName) const
{
//  TDBTableProcess_Slump void_process;
    TDBTableProcess_Universal void_process;

    if (0);

    else if (argParamName == PARAM_SHORT_NAME_SLUMP_EPSYLON_SL) return GetProcess_SLUMP ();
    else if (argParamName == PARAM_SHORT_NAME_SLUMP_P_SL      ) return GetProcess_SLUMP ();
    else if (argParamName == PARAM_SHORT_NAME_SLUMP_W_SL      ) return GetProcess_SLUMP ();

    // Так как для данного типа экспериментов существуют варианты, где не рассчитываются
    // какие-то отдельные числа, а только наборы значений, то возвращаем обработку даже для запроса
    // без имени параметра
    else if (argParamName == ""                               ) return GetProcess_SLUMP ();

    else return void_process;
}

/*------------------------------------------------------------------*/
/* Получение той обработки трёхосного сжатия, которая использвана в */
/* комбинированной для указанного параметра                         */
/*------------------------------------------------------------------*/

TDBTableProcess_Prs3 TDBAllProcessOfProba :: GetProcess_PRS3_FromCombined (QString argParamName) const
{
#ifdef __DELETED_FRAGMENT__
    TDBTableProcess_Prs3 void_process;

    void_process.ClearFull ();

    if (0);

    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_FI)
    {
        if (0);
        else if (ProcUsedInCombined_Fi_C == usedprocPRS3    ) return GetProcess_PRS3     ();
        else if (ProcUsedInCombined_Fi_C == usedprocPRS3_FCE) return GetProcess_PRS3_FCE ();
        else if (ProcUsedInCombined_Fi_C == usedprocPRS3_FC ) return GetProcess_PRS3_FC  ();

        // если данный параметр не рассчитан, но существует обработка, в которой он
        // может участвовать. то возвращается эта обработка
        else if (process_prs3    .ID > 0) return GetProcess_PRS3     ();
        else if (process_prs3_fce.ID > 0) return GetProcess_PRS3_FCE ();
        else if (process_prs3_fc .ID > 0) return GetProcess_PRS3_FC  ();

        else return void_process;
    }
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_C)
    {
        if (0);
        else if (ProcUsedInCombined_Fi_C == usedprocPRS3    ) return GetProcess_PRS3     ();
        else if (ProcUsedInCombined_Fi_C == usedprocPRS3_FCE) return GetProcess_PRS3_FCE ();
        else if (ProcUsedInCombined_Fi_C == usedprocPRS3_FC ) return GetProcess_PRS3_FC  ();

        // если данный параметр не рассчитан, но существует обработка, в которой он
        // может участвовать. то возвращается эта обработка
        else if (process_prs3    .ID > 0) return GetProcess_PRS3     ();
        else if (process_prs3_fce.ID > 0) return GetProcess_PRS3_FCE ();
        else if (process_prs3_fc .ID > 0) return GetProcess_PRS3_FC  ();

        else return void_process;
    }
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_E)
    {
        if (0);
        else if (ProcUsedInCombined_E == usedprocPRS3    ) return GetProcess_PRS3     ();
        else if (ProcUsedInCombined_E == usedprocPRS3_FCE) return GetProcess_PRS3_FCE ();
        else if (ProcUsedInCombined_E == usedprocPRS3_E  ) return GetProcess_PRS3_E   ();

        // если данный параметр не рассчитан, но существует обработка, в которой он
        // может участвовать. то возвращается эта обработка
        else if (process_prs3    .ID > 0) return GetProcess_PRS3     ();
        else if (process_prs3_fce.ID > 0) return GetProcess_PRS3_FCE ();
        else if (process_prs3_e  .ID > 0) return GetProcess_PRS3_E   ();

        else return void_process;
    }
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_E50)
    {
        if (0);
        else if (ProcUsedInCombined_E50 == usedprocPRS3    ) return GetProcess_PRS3     ();
        else if (ProcUsedInCombined_E50 == usedprocPRS3_FCE) return GetProcess_PRS3_FCE ();
        else if (ProcUsedInCombined_E50 == usedprocPRS3_E  ) return GetProcess_PRS3_E   ();

        // если данный параметр не рассчитан, но существует обработка, в которой он
        // может участвовать. то возвращается эта обработка
        else if (process_prs3    .ID > 0) return GetProcess_PRS3     ();
        else if (process_prs3_fce.ID > 0) return GetProcess_PRS3_FCE ();
        else if (process_prs3_e  .ID > 0) return GetProcess_PRS3_E   ();

        else return void_process;
    }
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_CU)
    {
        if (0);
        else if (ProcUsedInCombined_Cu == usedprocPRS3    ) return GetProcess_PRS3     ();
        else if (ProcUsedInCombined_Cu == usedprocPRS3_CU ) return GetProcess_PRS3_CU  ();

        // если данный параметр не рассчитан, но существует обработка, в которой он
        // может участвовать. то возвращается эта обработка
        else if (process_prs3    .ID > 0) return GetProcess_PRS3     ();
        else if (process_prs3_cu .ID > 0) return GetProcess_PRS3_CU  ();

        else return void_process;
    }

    else return void_process;
#endif /*__DELETED_FRAGMENT__*/

    TDBTableProcess_Prs3 process  ;
    TProcType            proc_type;
    GetProcessAndType_PRS3_FromCombined (argParamName, proc_type, process);
    return process;
}


TDBAllProcessOfProba :: TProcType TDBAllProcessOfProba :: GetProcType_PRS3_FromCombined (QString argParamName)
{
#ifdef __DELETED_FRAGMENT__
    TDBAllProcessOfProba :: TProcType result = usedprocNONE;

    if (0);
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_FI ) result = ProcUsedInCombined_Fi_C;
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_C  ) result = ProcUsedInCombined_Fi_C;
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_E  ) result = ProcUsedInCombined_E   ;
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_E50) result = ProcUsedInCombined_E50 ;
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_CU ) result = ProcUsedInCombined_Cu  ;

    return result;
#endif /*__DELETED_FRAGMENT__*/

    TDBTableProcess_Prs3 process  ;
    TProcType            proc_type;
    GetProcessAndType_PRS3_FromCombined (argParamName, proc_type, process);
    return proc_type;
}

void TDBAllProcessOfProba :: GetProcessAndType_PRS3_FromCombined (QString argParamName, TProcType &argProcType, TDBTableProcess_Prs3 &argProcess) const
{
    TDBTableProcess_Prs3 void_process;
    TProcType            void_proc_type;

    void_process.ClearFull ();
    void_proc_type = usedprocNONE;

    argProcType = void_proc_type;
    argProcess  = void_process  ;

    if (0);
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_FI)
    {
        if (0);
        else if (ProcUsedInCombined_Fi_C == usedprocPRS3    ) argProcType = usedprocPRS3    ;
        else if (ProcUsedInCombined_Fi_C == usedprocPRS3_FCE) argProcType = usedprocPRS3_FCE;
        else if (ProcUsedInCombined_Fi_C == usedprocPRS3_FC ) argProcType = usedprocPRS3_FC ;

        // если данный параметр не рассчитан, но существует обработка, в которой он
        // может участвовать. то возвращается эта обработка
        else if (process_prs3    .ID > 0) argProcType = usedprocPRS3    ;
        else if (process_prs3_fce.ID > 0) argProcType = usedprocPRS3_FCE;
        else if (process_prs3_fc .ID > 0) argProcType = usedprocPRS3_FC ;
    }
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_C)
    {
        if (0);
        else if (ProcUsedInCombined_Fi_C == usedprocPRS3    ) argProcType = usedprocPRS3    ;
        else if (ProcUsedInCombined_Fi_C == usedprocPRS3_FCE) argProcType = usedprocPRS3_FCE;
        else if (ProcUsedInCombined_Fi_C == usedprocPRS3_FC ) argProcType = usedprocPRS3_FC ;

        // если данный параметр не рассчитан, но существует обработка, в которой он
        // может участвовать. то возвращается эта обработка
        else if (process_prs3    .ID > 0) argProcType = usedprocPRS3    ;
        else if (process_prs3_fce.ID > 0) argProcType = usedprocPRS3_FCE;
        else if (process_prs3_fc .ID > 0) argProcType = usedprocPRS3_FC ;
    }
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_E)
    {
        if (0);
        else if (ProcUsedInCombined_E == usedprocPRS3    ) argProcType = usedprocPRS3    ;
        else if (ProcUsedInCombined_E == usedprocPRS3_FCE) argProcType = usedprocPRS3_FCE;
        else if (ProcUsedInCombined_E == usedprocPRS3_E  ) argProcType = usedprocPRS3_E  ;

        // если данный параметр не рассчитан, но существует обработка, в которой он
        // может участвовать. то возвращается эта обработка
        else if (process_prs3    .ID > 0) argProcType = usedprocPRS3    ;
        else if (process_prs3_fce.ID > 0) argProcType = usedprocPRS3_FCE;
        else if (process_prs3_e  .ID > 0) argProcType = usedprocPRS3_E  ;
    }
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_E50)
    {
        if (0);
        else if (ProcUsedInCombined_E50 == usedprocPRS3    ) argProcType = usedprocPRS3    ;
        else if (ProcUsedInCombined_E50 == usedprocPRS3_FCE) argProcType = usedprocPRS3_FCE;
        else if (ProcUsedInCombined_E50 == usedprocPRS3_E  ) argProcType = usedprocPRS3_E  ;

        // если данный параметр не рассчитан, но существует обработка, в которой он
        // может участвовать. то возвращается эта обработка
        else if (process_prs3    .ID > 0) argProcType = usedprocPRS3    ;
        else if (process_prs3_fce.ID > 0) argProcType = usedprocPRS3_FCE;
        else if (process_prs3_e  .ID > 0) argProcType = usedprocPRS3_E  ;
    }
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_CU)
    {
        if (0);
        else if (ProcUsedInCombined_Cu == usedprocPRS3    ) argProcType = usedprocPRS3    ;
        else if (ProcUsedInCombined_Cu == usedprocPRS3_CU ) argProcType = usedprocPRS3_CU ;

        // если данный параметр не рассчитан, но существует обработка, в которой он
        // может участвовать. то возвращается эта обработка
        else if (process_prs3    .ID > 0) argProcType = usedprocPRS3    ;
        else if (process_prs3_cu .ID > 0) argProcType = usedprocPRS3_CU ;
    }
/*
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_PUASSON)
    {
        argProcType = usedprocPRS3;
    }
    else if (argParamName == PARAM_SHORT_NAME_COMBINED_PRS3_DILATAN)
    {
        argProcType = usedprocPRS3;
    }
*/
    else
    {
        argProcType = usedprocPRS3;
    }

    if (0);
    else if (argProcType == usedprocPRS3    ) argProcess = GetProcess_PRS3     ();
    else if (argProcType == usedprocPRS3_FCE) argProcess = GetProcess_PRS3_FCE ();
    else if (argProcType == usedprocPRS3_FC ) argProcess = GetProcess_PRS3_FC  ();
    else if (argProcType == usedprocPRS3_E  ) argProcess = GetProcess_PRS3_E   ();
    else if (argProcType == usedprocPRS3_CU ) argProcess = GetProcess_PRS3_CU  ();

}

bool operator== (const TExperimentInProcessUsingDescription arg1, const TExperimentInProcessUsingDescription arg2)
{
    if (arg1.ExpID    != arg2.ExpID   ) return false;
    if (arg1.PartName != arg2.PartName) return false;
    return true ;
}
bool operator!= (const TExperimentInProcessUsingDescription arg1, const TExperimentInProcessUsingDescription arg2)
{
    return !(arg1 == arg2);
}


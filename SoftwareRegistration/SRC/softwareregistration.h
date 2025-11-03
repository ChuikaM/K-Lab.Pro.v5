#ifndef SOFTWAREREGISTRATION_H
#define SOFTWAREREGISTRATION_H

#include <QtCore>

class TSoftwareRegistration
{

  public:

    // constructor
    TSoftwareRegistration ();
    // destructor
   ~TSoftwareRegistration ();


    // Test for software registration
    bool Check ();

    // Clear registration rights if it needed
    void Clear ();

    // Get substring from activation code, which contains extra params
    QString GetExtraParams () {return ExtraParamsString;}

  private:

    bool IsNotRegistered () {return !Registered;}
    bool GetRegistration () ;
    bool ClearRegistration ();

    bool Registered;
    bool CheckForRegistration ();
    QString GetHardwareID ();

    QString ExtraParamsString;
};

#endif // SOFTWAREREGISTRATION_H

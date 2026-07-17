// This program is modeled after basic example B1
// For defining Construct PV and Scintillator LV pointer

#ifndef DetectorConstruction_h
#define DetectorConstruction_h 1

#include "G4VUserDetectorConstruction.hh"

class G4VPhysicalVolume;
class G4LogicalVolume;

class DetectorConstruction : public G4VUserDetectorConstruction
{
  public:
    DetectorConstruction() = default;
    ~DetectorConstruction() override = default;

    G4VPhysicalVolume* Construct() override;

    G4LogicalVolume* GetScintillatorLV() const { return fScintLV; }

  private:
    G4LogicalVolume* fScintLV = nullptr;
};

#endif
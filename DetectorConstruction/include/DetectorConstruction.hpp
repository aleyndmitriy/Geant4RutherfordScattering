#include "G4VUserDetectorConstruction.hh"

class G4VPhysicalVolume;
class G4LogicalVolume;

namespace RutherfordScattering
{
class DetectorConstruction : public G4VUserDetectorConstruction
{
public:
    DetectorConstruction() = default;
    virtual ~DetectorConstruction() override;

    virtual G4VPhysicalVolume* Construct() override;

private:
    G4VPhysicalVolume* defineVolumes();
};

}

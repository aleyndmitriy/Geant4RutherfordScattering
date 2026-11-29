#include "DetectorConstruction.hpp"

#include "G4Box.hh"
#include "G4Cons.hh"
#include "G4LogicalVolume.hh"
#include "G4NistManager.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"
#include "G4Trd.hh"
#include "G4Colour.hh"
#include "G4VisAttributes.hh"

namespace RutherfordScattering
{
    G4VPhysicalVolume* DetectorConstruction::Construct()
    {
        return this->defineVolumes();
    }

    G4VPhysicalVolume* DetectorConstruction::defineVolumes() {
        //Get nist material manager
        G4NistManager* nist = G4NistManager::Instance();

        // Выбор материала для среды
        G4Material* air_mat = nist->FindOrBuildMaterial("G4_AIR"); // воздух

        // размеры мирового объема
        G4double world_sizeX = 80 * cm;
        G4double world_sizeY = 80 * cm;
        G4double world_sizeZ = 80 * cm;

        // форма мирового объема (квадратный ящик)
        G4Box* solidWorld = new G4Box("world", 0.5 * world_sizeX, 0.5 * world_sizeY, 0.5 * world_sizeZ);
        G4LogicalVolume* logicWorld = new G4LogicalVolume(solidWorld, air_mat, "World");

        // атрибуты визуализации
        G4VisAttributes worldBoxVisAtt(G4Colour::White());
        logicWorld->SetVisAttributes(worldBoxVisAtt);


        //выбор материала рассеивателя
        G4Material* gold_mat = nist->FindOrBuildMaterial("G4_Au"); // золото

        // размеры рассеивателя
        G4double scattering_sizeX = 1 * mm;
        G4double scattering_sizeY = 80 * cm;
        G4double scattering_sizeZ = 80 * cm;

        // форма мирового объема (тонкая фольга)
        G4Box* scatteringBox = new G4Box("scatteringBox", 0.5 * scattering_sizeX, 0.5 * scattering_sizeY, 0.5 * scattering_sizeZ);
        G4LogicalVolume* scatteringLogicBox = new G4LogicalVolume(scatteringBox, gold_mat, "ScatteringLogicBox");

        G4VisAttributes scatteringLogicBoxVisAtt(G4Colour::Yellow());
        scatteringLogicBox->SetVisAttributes(scatteringLogicBoxVisAtt);

        // Размещение логических объемов в физическом пространстве

        G4bool checkOverlaps = true;

        G4VPhysicalVolume* physicsWorld = new G4PVPlacement(nullptr,  G4ThreeVector(), "PhysicsWorld", logicWorld, nullptr, false, 0 ,checkOverlaps);
        G4VPhysicalVolume* scatteringPhysicsBox = new G4PVPlacement(nullptr,  G4ThreeVector(), "ScatteringPhysicsBox", scatteringLogicBox, physicsWorld, false, 0 ,checkOverlaps);

       return  physicsWorld;

    }

    DetectorConstruction::~DetectorConstruction() {

    }
}

#include "DetectorConstruction.hh"
#include "G4RunManager.hh"
#include "G4NistManager.hh"
#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"
#include "SensitiveDet.hh"
#include "G4SDManager.hh"

DetectorConstruction::DetectorConstruction()
  : G4VUserDetectorConstruction(),
    fScoringVolume(nullptr) {}

DetectorConstruction::~DetectorConstruction() {}

G4VPhysicalVolume* DetectorConstruction::Construct() {
  G4NistManager* nist = G4NistManager::Instance();

  G4Material* world_mat = nist->FindOrBuildMaterial("G4_AIR");

  G4double world_size = 1*m;

  G4Box* solidWorld = new G4Box("World", 0.5*world_size, 0.5*world_size, 0.5*world_size);

  G4LogicalVolume* logicWorld = new G4LogicalVolume(solidWorld, world_mat, "World");

  G4VPhysicalVolume* physWorld = new G4PVPlacement(0, G4ThreeVector(), logicWorld, "World", 0, false, 0, true);

  // LYSO material
  G4Element* Lu = nist->FindOrBuildElement("Lu");
  G4Element* Y = nist->FindOrBuildElement("Y");
  G4Element* Si = nist->FindOrBuildElement("Si");
  G4Element* O = nist->FindOrBuildElement("O");

  G4Material* LYSO = new G4Material("LYSO", 7.1*g/cm3, 4);
  LYSO->AddElement(Lu, 0.714);
  LYSO->AddElement(Y, 0.040);
  LYSO->AddElement(Si, 0.063);
  LYSO->AddElement(O, 0.183);

  // Cube size - arbitrary, say 5 cm
  G4double cube_frame_x = 20*cm;
  G4double cube_frame_y = 5*cm;
  G4double cube_frame_z = 5*cm;

  G4Box* solidFrame = new G4Box("Frame", 0.5*cube_frame_x, 0.5*cube_frame_y, 0.5*cube_frame_z);
  G4LogicalVolume* logicFrame = new G4LogicalVolume(solidFrame, world_mat, "Frame");
  new G4PVPlacement(0, G4ThreeVector(), logicFrame, "Frame", logicWorld, false, 0, true);

  G4double cube_size = 5*cm;

  G4Box* solidCube = new G4Box("Cube", 0.5*cube_size, 0.5*cube_size, 0.5*cube_size);

  G4LogicalVolume* logicCube = new G4LogicalVolume(solidCube, LYSO, "Cube");
  for(int i = 0; i < 4; ++i) {
    G4double x = (i - 1.5)*cube_frame_x/4;
    new G4PVPlacement(0, G4ThreeVector(x, 0, 0), logicCube, "Cube", logicFrame, false, i, true);
  }
 // new G4PVPlacement(0, G4ThreeVector(), logicCube, "Cube", logicWorld, false, 0, true);

  //fScoringVolume = logicCube;

  return physWorld;
}

void DetectorConstruction::ConstructSDandField() {
  G4String sdName = "SensitiveDetector";
  SensitiveDet* aSD = new SensitiveDet(sdName, "HitsCollection");
  G4SDManager::GetSDMpointer()->AddNewDetector(aSD);
  SetSensitiveDetector("Cube", aSD);
}
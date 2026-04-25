#include "SteppingAction.hh"
#include "RunAction.hh"
#include "DetectorConstruction.hh"
#include "G4Step.hh"

SteppingAction::SteppingAction(const DetectorConstruction* det) : G4UserSteppingAction(), fDetector(det) {}

SteppingAction::~SteppingAction() {}

void SteppingAction::UserSteppingAction(const G4Step* step) {
 /* G4LogicalVolume* volume = step->GetPreStepPoint()->GetTouchableHandle()->GetVolume()->GetLogicalVolume();
  if (volume != fDetector->GetScoringVolume()) return;

  G4double edep = step->GetTotalEnergyDeposit();
  if (edep == 0.) return;
  RunAction::FillTree(edep);*/
}
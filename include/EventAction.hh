#include "G4UserEventAction.hh"

#include "SensitiveDet.hh"

#include "globals.hh"

class EventAction : public G4UserEventAction {
public:
  EventAction();
  virtual ~EventAction();
  virtual void BeginOfEventAction(const G4Event* anEvent);
  virtual void EndOfEventAction(const G4Event* anEvent);    
private:
    SensitiveHitsCollection* GetHitsCollection(G4int hcID, const G4Event* event) const;
    G4int fHitsCollectionID;
};

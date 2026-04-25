#include "EventAction.hh"
#include "RunAction.hh"
#include "G4Event.hh"
#include "G4HCofThisEvent.hh"
#include "G4SDManager.hh"
#include "G4ios.hh" 
#include "SensitiveHit.hh"
#include "SensitiveDet.hh"

#include "G4RunManager.hh"
#include "G4Event.hh"
#include "G4SDManager.hh"
#include "G4HCofThisEvent.hh"
#include "G4UnitsTable.hh"

#include "Randomize.hh"
#include <iomanip>


EventAction::EventAction() : G4UserEventAction() {
    fHitsCollectionID = -1;
}

EventAction::~EventAction() {}

void EventAction::BeginOfEventAction(const G4Event* anEvent) {
}

SensitiveHitsCollection* EventAction::GetHitsCollection(G4int hcID, const G4Event* event) const {
    G4HCofThisEvent* hce = event->GetHCofThisEvent();
    if (!hce) {
        G4ExceptionDescription msg;
        msg << "No hits collection of this event found.";
        G4Exception("EventAction::GetHitsCollection()", "MyCode0002", JustWarning, msg);
        return nullptr;
    }

    SensitiveHitsCollection* hitsCollection = static_cast<SensitiveHitsCollection*>(hce->GetHC(hcID));
    if (!hitsCollection) {
        G4ExceptionDescription msg;
        msg << "Cannot access hits collection ID " << hcID;
        G4Exception("EventAction::GetHitsCollection()", "MyCode0003", JustWarning, msg);
        return nullptr;
    }

    return hitsCollection;
}

void EventAction::EndOfEventAction(const G4Event* anEvent) {
    if (fHitsCollectionID == -1) {
        fHitsCollectionID = G4SDManager::GetSDMpointer()->GetCollectionID("HitsCollection");
        G4cout << "HitsCollection ID: " << fHitsCollectionID << G4endl;
    }

     SensitiveHitsCollection* hitsCollection = GetHitsCollection(fHitsCollectionID, anEvent);
    if (!hitsCollection) {
        G4ExceptionDescription msg;
        msg << "Cannot access hits collection ID " << fHitsCollectionID;
        G4Exception("EventAction::EndOfEventAction()", "MyCode0001", JustWarning, msg);
        return;
    }

    G4int nofHits = hitsCollection->entries();
    G4cout << "Number of hits in this event: " << nofHits << G4endl;
    if (nofHits > 0) {
        double edep1 = (*hitsCollection)[0]->GetEdep();
        double edep2 = (*hitsCollection)[1]->GetEdep();
        double edep3 = (*hitsCollection)[2]->GetEdep();
        double edep4 = (*hitsCollection)[3]->GetEdep();
        RunAction::FillTree(edep1, edep2, edep3, edep4);
    }
}
#pragma once

#include "G4UserEventAction.hh"
#include "globals.hh"

class G4Event;

class EventAction : public G4UserEventAction
{
public:
  EventAction();
  ~EventAction() override;
  
  void BeginOfEventAction(const G4Event*) override;
  void EndOfEventAction(const G4Event*) override;

  // Master-thread summary accessors
  static G4long GetNEvents();
  static G4long GetNAnyHit();
  static G4long GetNMuonHit();
  static G4long GetNElecHit();
  static G4double GetEdepSum();

  static G4long GetNStops();
  static G4long GetNDecays();
  static G4long GetNDT();

  // Existing diagnostics
  void AddScintEdep(G4double edep);
  void MarkMuonHit(G4double t);
  void MarkElectronHit(G4double t);

  // New: lifetime scoring
  void RecordMuonStop(G4int trackID, G4double tStop);
  void RecordDecayElectron(G4int parentID, G4double tDecay, G4double edep);

private:
  // Per-event diagnostics
  G4double fEdepScint = 0.0;
  G4bool   fMuonHit   = false;
  G4bool   fElecHit   = false;
  G4double fTMuFirst  = -1.0;
  G4double fTEFirst   = -1.0;

  // Per-event lifetime state
  G4bool   fHasStop   = false;
  G4bool   fHasDecay  = false;
  G4int    fMuonTrackID = -1;
  G4double fTStop     = -1.0;
  G4double fTDecay    = -1.0;
};
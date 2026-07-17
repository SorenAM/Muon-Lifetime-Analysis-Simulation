#include "RunAction.hh"

#include "EventAction.hh"
#include "G4Threading.hh"
#include "G4SystemOfUnits.hh"
#include "G4Run.hh"
#include "G4ios.hh"

void RunAction::BeginOfRunAction(const G4Run*)
{
  // Nothing required.
}

void RunAction::EndOfRunAction(const G4Run*)
{
  if (!G4Threading::IsMasterThread()) return;

  G4cout << "\n=== Scintillator scoring summary ===\n"
         << "Total events processed: " << EventAction::GetNEvents() << "\n"
         << "Events with any scint activity: " << EventAction::GetNAnyHit() << "\n"
         << "Events with muon hit in scint: " << EventAction::GetNMuonHit() << "\n"
         << "Events with e-/e+ hit in scint: " << EventAction::GetNElecHit() << "\n"
         << "Total scint Edep (MeV): " << (EventAction::GetEdepSum() / MeV) << "\n\n"
         << "=== Lifetime candidate summary ===\n"
         << "Events with muon stop in scint: " << EventAction::GetNStops() << "\n"
         << "Events with decay e± matched to stopped muon: " << EventAction::GetNDecays() << "\n"
         << "Events written with Δt>0: " << EventAction::GetNDT() << "\n"
         << "Files: scintillator_scoring.csv, muon_lifetime_candidates.csv\n"
         << "===================================\n\n";
}
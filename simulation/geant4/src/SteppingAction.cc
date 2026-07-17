#include "SteppingAction.hh"
#include "EventAction.hh"

#include "G4Step.hh"
#include "G4Track.hh"
#include "G4VPhysicalVolume.hh"
#include "G4SystemOfUnits.hh"

SteppingAction::SteppingAction(EventAction* eventAction)
: fEventAction(eventAction)
{}

SteppingAction::~SteppingAction() {}

void SteppingAction::UserSteppingAction(const G4Step* step)
{
  // Only steps inside scintillator volume
  auto* vol = step->GetPreStepPoint()->GetTouchableHandle()->GetVolume();
  if (!vol) return;
  if (vol->GetName() != "ScintPV") return;

  auto* track = step->GetTrack();
  const auto& pname = track->GetDefinition()->GetParticleName();
  const G4double t = track->GetGlobalTime();

  // Energy deposition in scintillator
  const G4double edep = step->GetTotalEnergyDeposit();
  if (edep > 0.0) {
    fEventAction->AddScintEdep(edep);
  }

  // Quick diagnostics
  if (pname == "mu+" || pname == "mu-") {
    fEventAction->MarkMuonHit(t);
  } else if (pname == "e-" || pname == "e+") {
    fEventAction->MarkElectronHit(t);
  }

  // --- Lifetime logic ---
  // 1) Record muon stop time when KE is small in scintillator. (Firing range 250-1k MeV so we want < ~.1%)
  if (pname == "mu+") {
    const G4double ke = track->GetKineticEnergy();
    const auto status = track->GetTrackStatus();

    if (ke < 10.0*keV || status == fStopButAlive || status == fStopAndKill) {
      fEventAction->RecordMuonStop(track->GetTrackID(), t);
    }
    return;
  }

  // 2) Record decay electron/positron time only if it comes from that muon
  if (pname == "e-" || pname == "e+") {
    fEventAction->RecordDecayElectron(track->GetParentID(), t, edep);
    return;
  }
}
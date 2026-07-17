#include "EventAction.hh"

#include "G4Event.hh"
#include "G4SystemOfUnits.hh"
#include "G4AutoLock.hh"
#include "G4ios.hh"

#include <fstream>
#include <iomanip>

namespace {
  G4Mutex gOutMutex = G4MUTEX_INITIALIZER;

  std::ofstream gCsvScint;
  std::ofstream gCsvDT;

  bool gScintHeaderWritten = false;
  bool gDTHeaderWritten = false;

  // Totals
  G4long   gNEvents   = 0;
  G4long   gNAnyHit   = 0;
  G4long   gNMuonHit  = 0;
  G4long   gNElecHit  = 0;
  G4double gEdepSum   = 0.0;

  G4long   gNStops    = 0;
  G4long   gNDecays   = 0;
  G4long   gNDT       = 0;

  bool FileIsEmpty(const char* fname)
  {
    std::ifstream f(fname, std::ios::ate | std::ios::binary);
    if (!f.is_open()) return true;
    return (f.tellg() == 0);
  }

  void EnsureFilesOpenLocked()
  {
    // Append mode so you can keep adding to existing files.
    if (!gCsvScint.is_open()) {
      const bool empty = FileIsEmpty("scintillator_scoring.csv");
      gCsvScint.open("scintillator_scoring.csv", std::ios::out | std::ios::app);
      if (empty) {
        gCsvScint << "event_id,edep_scint_MeV,muon_hit,electron_hit,t_mu_first_ns,t_e_first_ns\n";
      }
      gScintHeaderWritten = true;
    }

    if (!gCsvDT.is_open()) {
      const bool empty = FileIsEmpty("muon_lifetime_candidates.csv");
      gCsvDT.open("muon_lifetime_candidates.csv", std::ios::out | std::ios::app);
      if (empty) {
        gCsvDT << "event_id,delta_t_us,t_stop_us,t_decay_us,edep_scint_MeV\n";
      }
      gDTHeaderWritten = true;
    }
  }
}

EventAction::EventAction() {}
EventAction::~EventAction() {}

void EventAction::BeginOfEventAction(const G4Event*)
{
  // diagnostics
  fEdepScint = 0.0;
  fMuonHit   = false;
  fElecHit   = false;
  fTMuFirst  = -1.0;
  fTEFirst   = -1.0;

  // lifetime
  fHasStop     = false;
  fHasDecay    = false;
  fMuonTrackID = -1;
  fTStop       = -1.0;
  fTDecay      = -1.0;
}

void EventAction::AddScintEdep(G4double edep) { fEdepScint += edep; }

void EventAction::MarkMuonHit(G4double t)
{
  if (!fMuonHit) { fMuonHit = true; fTMuFirst = t; }
}

void EventAction::MarkElectronHit(G4double t)
{
  if (!fElecHit) { fElecHit = true; fTEFirst = t; }
}

void EventAction::RecordMuonStop(G4int trackID, G4double tStop)
{
  if (!fHasStop) {
    fHasStop = true;
    fMuonTrackID = trackID;
    fTStop = tStop;
  }
}

void EventAction::RecordDecayElectron(G4int parentID, G4double tDecay, G4double edep)
{
  if (!fHasStop || fHasDecay) return;
  if (parentID != fMuonTrackID) return;
  if (edep < 10.0*keV) return;   // suppress tiny deposits
  fHasDecay = true;
  fTDecay = tDecay;
}

void EventAction::EndOfEventAction(const G4Event* event)
{
  const G4bool anyHit = (fEdepScint > 0.0) || fMuonHit || fElecHit;

  // Ensure files exist (append) + headers (thread-safe)
  {
    G4AutoLock lock(&gOutMutex);
    EnsureFilesOpenLocked();
  }

  // Write scintillator scoring row for any-hit events
  if (anyHit) {
    G4AutoLock lock(&gOutMutex);
    gCsvScint << event->GetEventID() << ","
              << std::fixed << std::setprecision(6) << (fEdepScint / MeV) << ","
              << (fMuonHit ? 1 : 0) << ","
              << (fElecHit ? 1 : 0) << ","
              << std::fixed << std::setprecision(3)
              << (fTMuFirst >= 0 ? fTMuFirst / ns : -1.0) << ","
              << (fTEFirst >= 0 ? fTEFirst / ns : -1.0) << "\n";
  }

  // Write lifetime candidate row only when stop+decay found
  if (fHasStop && fHasDecay) {
    const G4double dt = fTDecay - fTStop;
    if (dt > 0) {
      G4AutoLock lock(&gOutMutex);
      gCsvDT << event->GetEventID() << ","
             << std::fixed << std::setprecision(6)
             << (dt / microsecond) << ","
             << (fTStop / microsecond) << ","
             << (fTDecay / microsecond) << ","
             << (fEdepScint / MeV) << "\n";
      gNDT++;
    }
  }

  // Update totals
  {
    G4AutoLock lock(&gOutMutex);
    gNEvents++;
    if (anyHit)  gNAnyHit++;
    if (fMuonHit) gNMuonHit++;
    if (fElecHit) gNElecHit++;
    gEdepSum += fEdepScint;

    if (fHasStop)  gNStops++;
    if (fHasDecay) gNDecays++;
  }
}

// ---- Getter implementations (must NOT be inside EndOfEventAction) ----
G4long   EventAction::GetNEvents()  { return gNEvents; }
G4long   EventAction::GetNAnyHit()  { return gNAnyHit; }
G4long   EventAction::GetNMuonHit() { return gNMuonHit; }
G4long   EventAction::GetNElecHit() { return gNElecHit; }
G4double EventAction::GetEdepSum()  { return gEdepSum; }

G4long   EventAction::GetNStops()   { return gNStops; }
G4long   EventAction::GetNDecays()  { return gNDecays; }
G4long   EventAction::GetNDT()      { return gNDT; }
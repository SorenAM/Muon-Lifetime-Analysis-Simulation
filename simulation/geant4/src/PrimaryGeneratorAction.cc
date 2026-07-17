#include "PrimaryGeneratorAction.hh"
#include "Randomize.hh"
#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4SystemOfUnits.hh"
#include "CLHEP/Units/PhysicalConstants.h"
#include "G4Event.hh"
#include <cmath>

PrimaryGeneratorAction::PrimaryGeneratorAction()
{
  fGun = new G4ParticleGun(1);

  auto* particleTable = G4ParticleTable::GetParticleTable();
  auto* muplus = particleTable->FindParticle("mu+");
  fGun->SetParticleDefinition(muplus);

  // Just for visualization testing:
  fGun->SetParticleEnergy(200.0*MeV);             // about 10% of realistic atm mu
  fGun->SetParticlePosition({0, +1.0*m, 0});      // start above setup
  fGun->SetParticleMomentumDirection({0, -1, 0}); // shoot downward
}

PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
  delete fGun;
}

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{
  // ---------- Source plane ----------
  const G4double y0 = 0.40*m;  // just above top shielding
  const G4double hx = 0.35*m;
  const G4double hz = 0.35*m;

  const G4double x = (2.0*G4UniformRand() - 1.0) * hx;
  const G4double z = (2.0*G4UniformRand() - 1.0) * hz;

  fGun->SetParticlePosition(G4ThreeVector(x, y0, z));

  // ---------- Direction: downward hemisphere with cos^n(theta) ----------
  const G4double n = 2.0;                 // cos^2(theta)
  const G4double thetaMax = 30.0*deg;     // limit spread
  const G4double c0 = std::cos(thetaMax); // lower bound on cos(theta)

  // Sample cos(theta) in [c0, 1] with weight cos^n(theta):
  // CDF: (c^(n+1) - c0^(n+1)) / (1 - c0^(n+1)) = u
  const G4double u = G4UniformRand();
  const G4double c0p = std::pow(c0, n+1.0);
  const G4double cosT = std::pow(u*(1.0 - c0p) + c0p, 1.0/(n+1.0));
  const G4double sinT = std::sqrt(1.0 - cosT*cosT);

  const G4double phi = 2.0 * CLHEP::pi * G4UniformRand();

  const G4double dx = sinT * std::cos(phi);
  const G4double dz = sinT * std::sin(phi);
  const G4double dy = -cosT;  // downward

  fGun->SetParticleMomentumDirection(G4ThreeVector(dx, dy, dz));

  fGun->GeneratePrimaryVertex(anEvent);
}
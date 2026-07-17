#pragma once

#include "G4UserSteppingAction.hh"
#include "globals.hh"

class EventAction;

class SteppingAction : public G4UserSteppingAction
{
public:
  explicit SteppingAction(EventAction* eventAction);
  ~SteppingAction() override;

  void UserSteppingAction(const G4Step* step) override;

private:
  EventAction* fEventAction = nullptr;
};
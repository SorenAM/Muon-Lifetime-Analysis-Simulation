#include "ActionInitialization.hh"

#include "PrimaryGeneratorAction.hh"
#include "RunAction.hh"
#include "EventAction.hh"
#include "SteppingAction.hh"

void ActionInitialization::BuildForMaster() const
{
  // Master thread
  SetUserAction(new RunAction());
}

void ActionInitialization::Build() const
{
  auto* eventAction = new EventAction();
  // Worker threads:
  SetUserAction(new PrimaryGeneratorAction());
  SetUserAction(new RunAction());
  SetUserAction(eventAction);
  SetUserAction(new SteppingAction(eventAction));
}
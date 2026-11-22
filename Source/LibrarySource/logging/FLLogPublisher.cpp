#include "FLLogPublisher.h"

FLLogPublisher::~FLLogPublisher() {}

void FLLogPublisher::Publish(const FLLogEvent *pEvent) {
  if (pEvent != NULL)
    DoPublish(pEvent);
}

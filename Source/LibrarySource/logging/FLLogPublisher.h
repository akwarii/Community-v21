#ifndef __FLLOGPUBLISHER_H__
#define __FLLOGPUBLISHER_H__

#include "FLLogCommon.h"
#include "FLLogEvent.h"

// Receives the lines of a log besides its file (FLLOG_ADD_PUBLISHER). Publish
// is called on the thread that logs, under the log's lock.
class FLLogPublisher {
public:
  virtual ~FLLogPublisher();

  void Publish(const FLLogEvent *pEvent);

private:
  virtual void DoPublish(const FLLogEvent *pEvent) = 0;
};

#endif

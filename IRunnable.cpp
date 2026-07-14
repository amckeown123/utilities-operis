#include <IRunnable.h>

class IRunnable {

public:
    /**
     * Runs this operation.
     */
    virtual void run() =0;

	// Virtual destructor is crucial for proper cleanup of derived objects
	virtual ~IRunnable() {}
};

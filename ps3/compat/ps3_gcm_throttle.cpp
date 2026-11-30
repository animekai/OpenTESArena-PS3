// Keep SDL's flip wait as a no-op (the only variant that boots in RPCS3) but
// pace presents to ~30 Hz so the RSX flip queue has time to drain between
// frames. The unthrottled version reaches ~63 frames before gcmSetFlip blocks.
#include <unistd.h>

extern "C" void __wrap_gcmSetWaitFlip(void *context)
{
	(void)context;
	usleep(33000);
}

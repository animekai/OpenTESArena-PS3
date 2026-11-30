#include <rsx/gcm_sys.h>

// SDL2's PSL1GHT backend calls gcmSetWaitFlip() before busy-waiting on
// gcmGetFlipStatus(). Mapper-PS3 flips reliably without that RSX wait command,
// and in RPCS3 the combination can leave the flip status stuck. Intercept the
// call with --wrap and turn it into a no-op.
extern "C" void __wrap_gcmSetWaitFlip(gcmContextData *context)
{
	(void)context;
}

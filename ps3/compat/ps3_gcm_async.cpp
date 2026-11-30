// SDL2/PSL1GHT's renderer presents with:
//   gcmSetFlip() -> rsxFlushBuffer() -> gcmSetWaitFlip() ->
//   while (gcmGetFlipStatus() != 0) usleep(200) -> gcmResetFlipStatus()
//
// In RPCS3 the real gcmSetWaitFlip() never makes gcmGetFlipStatus() drop to
// zero, so the PPU thread spins forever inside SDL_RenderPresent(). Removing
// gcmSetWaitFlip() entirely avoids the spin but fills the ~64-entry flip queue.
//
// Keep the real wait command (so RSX retires each flip) and make the status
// query always report "no flip yet", which lets SDL leave its polling loop.
// A small sleep keeps the enqueue rate near 60 Hz so the RSX queue can drain.
#include <rsx/gcm_sys.h>
#include <unistd.h>

extern "C" void __real_gcmSetWaitFlip(gcmContextData *context);
extern "C" void __real_gcmResetFlipStatus();

extern "C" void __wrap_gcmSetWaitFlip(gcmContextData *context)
{
	__real_gcmSetWaitFlip(context);
	usleep(16000);
}

extern "C" u32 __wrap_gcmGetFlipStatus()
{
	return 0;
}

extern "C" void __wrap_gcmResetFlipStatus()
{
	__real_gcmResetFlipStatus();
}

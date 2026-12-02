#include "replay_recording.h"
#include "pc_replay_storage.h"

_Alignas(64) ReplayRecording g_recorded_replay;
_Alignas(64) ReplayCardFile g_replay_file_loaded;

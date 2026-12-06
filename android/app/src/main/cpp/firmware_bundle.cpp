// Android NDK bundle: compile the original firmware UI as a single translation unit.
// Arduino concatenates the main .ino first, then other .ino files alphabetically.
// Hardware-specific sections are guarded with TAMAPOKE_ANDROID in the source files.

#include "TamaPoke.ino"

// Helpers first (other .ino files depend on these).
#include "text.ino"
#include "pet_anim.ino"
#include "render.ino"
#include "scene.ino"
#include "screens.ino"
#include "touch.ino"
#include "pokedex.ino"
#include "shop.ino"

// Feature UI (alphabetical-ish among themselves)
#include "console.ino"
#include "farm_ui.ino"
#include "friend_play.ino"
#include "fun.ino"
#include "guest_scene.ino"
#include "guest_ui.ino"
#include "gyms.ino"
#include "link_ui.ino"
#include "mail_ui.ino"
#include "sports.ino"
#include "wifi_ui.ino"

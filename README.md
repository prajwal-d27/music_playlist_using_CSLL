# Music Playlist Manager using a Circular Singly Linked List (CSLL)

## Branches
- **`main`**: Pure C terminal DSA implementation (`playlist.c`) + interactive browser demo (`index.html`) replicating the CSLL (`start`, `current`, `count`, `next`) in vanilla JavaScript with Bootstrap 5.
- **`c-integration`**: Keeps `playlist.c` intact and adds a native C bridge (`c_bridge.c`) + local Python HTTP bridge (`server.py`) so the webpage calls the compiled C data structure directly.

## Core C Design (`playlist.c`)
- `struct song` (`typedef struct song *SONG`): `title`, `artist`, `duration_sec`, `struct song *next`
- `struct playlist` (`typedef struct playlist *PLAYLIST`): `SONG start`, `SONG current`, `int count`
- Operations: `add_song`, `queue_next_song`, `delete_song` (prompts for artist when duplicate titles exist), `play_next`, and `display_playlist` (`do-while` ring traversal).
- Initial songs: `"Believer"` (Imagine Dragons), `"Ordinary"` (Alex Warren), `"Unstoppable"` (Sia).

## Running (`main` branch)
- **Webpage (JS Replication):** Open `index.html` directly in any browser.
- **C Terminal Program:**
  ```bash
  gcc -Wall -Wextra playlist.c -o playlist
  ./playlist
  ```

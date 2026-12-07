# Music Playlist Manager using a Circular Singly Linked List (CSLL)

Pure C terminal DSA implementation (`playlist.c`) paired with an interactive Bootstrap 5 + Vanilla JS browser demo (`index.html`) replicating the exact Circular Singly Linked List structure (`start`, `current`, `count`, `next`).

## Core C Design (`playlist.c`)
- `struct song` (`typedef struct song *SONG`): `title`, `artist`, `duration_sec`, `struct song *next`
- `struct playlist` (`typedef struct playlist *PLAYLIST`): `SONG start`, `SONG current`, `int count`
- Operations: `add_song`, `queue_next_song`, `delete_song` (prompts for artist when duplicate titles exist), `play_next`, and `display_playlist` (`do-while` ring traversal).
- Initial songs: `"Believer"` (Imagine Dragons), `"Ordinary"` (Alex Warren), `"Unstoppable"` (Sia).

## Running
- **Webpage (Browser Demo):** Open `index.html` directly in any browser.
- **C Terminal Program:**
  ```bash
  gcc -Wall -Wextra playlist.c -o playlist
  ./playlist
  ```

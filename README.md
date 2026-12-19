Making this without AI was incredibly frustrating.

To run: 
make
make run
make clean

*this is on mac.

C-Unplugged has the following capability:
1. View and Create a persistent Log.
2. Create, Manage, Manipulate Albums which are persistent.
3. Add, Play, Play Next, Play Previous, Remove song from playlist
4. List/View all Songs
5. List/View All Albums
6. Add Album to Playlist

In terms of terminology internally a playlist is the spotify queue and album is spotify playlist.
If you remove a duplicate a song from an album, it is index based.
If you remove from a playlist, it removes the first one (as it's circular and there is no "first" song)

**Reasonable Assumptions:**
***NO SONG HAS A PIPE (|) IN THE NAME. THIS CAN BE CHANGED BY CHANGING THE del in code and the sscanf.***
Every datastructure excluding files must be a linked list (ugh why)
Song Data: Uniqe ID, Name, Artist, Year of Publishing
Album Data: Unique ID, and just every song
No need to create files for every song file considering there's no need to play. i.e All songs will be stored in 1 file (the song library)
Albums each have their own file and one album library with each album's location
Log File will be actual commands not converted into plain language
No need to log invalid/non-executed cmds
~~No duplicates in Playlists(Queues) and Albums(Playlists)~~ WRONG :(


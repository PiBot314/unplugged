Instructions for TA.
1. To add a song, in song library, increment the song counter by 1, and THEN add a song.
and the opposite to remove a song. The song library is static from perspective of consumer/user
2. If you add/remove an album, you MUST alter the ids.txt file to match and you CANNOT repeat auids.
3. In short just follow the conventions written in formats.txt if making any changes to files directly. As a user instructions will be provided on how to do the main functions.
(if you change 1 file without changing the interdependencies it sort of breaks, but that's all backend. Never going to reach a user.)

# CPro’25 Assignment 2
Create, Manage and Save Albums,
Play Music Playlist

The following functionalities are a must for the user as per the requirements -

~~1. Command to list all the songs in the library~~
~~2. Command to list all albums in the user’s library~~
~~3. View, Add, Delete songs of a specific album~~
~~4. The album should be saved even after the program exits and should be loaded the next time the same program is run~~
5. Add an album to current playlist
6. Play next, previous, remove, add song from playlist
7. Make sure the playlist is in loop. The songs should cycle back in the same order
~~8. Log File should be accross sessions i.e it should contain all commands used for every run of the application.~~

NOTE : 
2. Use LinkedList wherever a datastructure is necessary

Key Doubts Resolved
File handling for saving user info and user playlists. Linkedlist for songs queue
You can keep the songs metadata file static as well, no need to add functionality to edit them.
Album = custom playlist of selected songs which will be saved accross runs. And a Song queue for the current songs which are added to the queue either as a song or a playlist

__________________________________________

Reasonable Assumptions:
Every datastructure excluding files must be a linked list (ugh why)
Song Data: Uniqe ID, Name, Artist, Year of Publishing
Album Data: Unique ID, and just every song
No need to create files for every song file considering there's no need to play. i.e All songs will be stored in 1 file (the song library)
Albums each have their own file and one album library with each album's location
Log File will be actual commands not converted into plain language
No need to log invalid/non-executed cmds
~~No duplicates in Playlists(Queues) and Albums(Playlists)~~ WRONG :(
No song has a pipe in the name.
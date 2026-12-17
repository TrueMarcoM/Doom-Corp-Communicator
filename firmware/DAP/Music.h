#pragma once

class Music {
private:
  int optionCount;
public:
  Music(int musicOptionCount) {

  }
}

//Imagine folders here
//Artist1 -> Song1, Song2
//Artist2 -> Song1, Song2, ... , Song 7
//How will the optionCount and such work?
//Potentially will reuse optionCount, but update it based on what folder is chosen.
//If activeArtist == 3, then optionCount = "read how many exist here". 
//When it backs out of the artist folder, it reverts to its previous optionCount, based on its location.
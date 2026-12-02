#ifndef ALBUM_H
#define ALBUM_H

#include "Song.h"

#include <vector>

class Album : public PlaylistElement
{
public:
	using WPtr = std::weak_ptr<Album>;
	
	using SPtr = std::shared_ptr<Album>;


	Album(std::string const& name, std::string artist);

	void Accept(IPlaylistVisitor& visitor) const override;

	std::string_view GetArtist() const;


private:
	
	void Add(Song::SPtr song);

	std::string mArtist;

	std::vector<Song::SPtr> mSongs;



};

#endif
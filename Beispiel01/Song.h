#ifndef SONG_H
#define SONG_H

#include "PlaylistElement.h"
class Album;

#include <string>
#include <memory>


class Song : public PlaylistElement
{
public:
	using SPtr = std::shared_ptr<Song>;


	Song(std::string const& name, size_t const duration, std::weak_ptr<Album> album);


	void Accept(IPlaylistVisitor& visitor) const override;

	std::string_view GetAlbumName() const;

	std::string_view GetArtist() const;

	size_t GetDuration() const;

	

private:

	size_t const mDuration;


	std::weak_ptr<Album> mAlbum;

};

#endif
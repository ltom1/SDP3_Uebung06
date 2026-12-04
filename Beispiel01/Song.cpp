#include "Song.h"
#include "IPlaylistVisitor.h"
#include <stdexcept>

static std::string const cErrNoArtist = "unknown artist";
static std::string const cErrNoAlbum = "unknown album";
static std::string const cErrAlbumDeleted = "Album does not exist anymore.";

Song::Song(std::string const& name, size_t const duration) :
	PlaylistElement{ name },
	mDuration{ duration }
{}

void Song::Accept(IPlaylistVisitor& visitor) const
{
	visitor.Visit(*this);
	
}

std::string_view Song::GetSongName() const
{
	return GetName();
}

std::string_view Song::GetAlbumName() const
{
	if (auto album = mAlbum.lock())
	{
		return album->GetName(); // Album exists
	}
	else
	{
		return cErrNoAlbum; // Album does not exist
	}
}


std::string_view Song::GetArtist() const
{
	if (auto album = mAlbum.lock())
	{
		return album->GetArtist(); // Album exists
	}
	else
	{
		return cErrNoArtist; // Album does not exist
	}
}


size_t Song::GetDuration() const
{
	return mDuration;
}

Song::SPtr Song::Construct(std::string const& name, size_t const duration, Album::WPtr album)
{
	
	if (Album::SPtr sharedAlbum = album.lock())
	{
		SPtr newSong = std::make_shared<Song>(name, duration); // Make song with CTor
		
		sharedAlbum->Add(newSong); // add Song to existing album
	}
	else
	{
		throw std::invalid_argument(cErrAlbumDeleted);
	}

}

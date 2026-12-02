#include "Song.h"
#include "IPlaylistVisitor.h"
#include <stdexcept>

static std::string const cErrNoArtist = "unknown artist";
static std::string const cErrNoAlbum = "unknown album";
static std::string const cErrAlbumDeleted = "Album does not exist anymore.";

Song::Song(std::string const& name, size_t const duration, std::weak_ptr<Album> album) :
	PlaylistElement{ name },
	mDuration{ duration },
	mAlbum{ album }
{}

void Song::Accept(IPlaylistVisitor & visitor) const
{
	visitor.Visit(std::make_shared<Song>(*this));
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

Song::SPtr Song::MakeSong(std::string const& name, size_t const duration, std::weak_ptr<Album> album)
{
	SPtr song = std::make_shared<Song>(name, duration, album);

	if (auto alb = song->mAlbum.lock())
	{
		alb->Add(song);
	}
	else
	{
		throw std::runtime_error(cErrAlbumDeleted);
	}

	return song;
}

#include "PrintVisitor.h"
#include "AccumulateVisitor.h"
#include <ostream>
#include <format>
#include <cassert>

static auto constexpr cErrOst = "Bad ostream";

PrintVisitor::PrintVisitor(std::ostream& ost) :
	mStream{ ost }
{
	if (!ost.good()) throw std::invalid_argument(cErrOst);
}

void PrintVisitor::Visit(Song const& song)
{
	mStream << std::format("{:>{}}. {} << {} << {}\n",
		++mSongNum,
		mIndent + 1,
		song.GetName(),
		FormatDuration(song.GetDuration()),
		song.GetArtist()
	);

	if (!mStream.good()) throw std::runtime_error(cErrOst);
}

void PrintVisitor::Visit(Album const& album)
{
	AccumulateVisitor am;
	album.Accept(am);

	mStream << std::format("{}Album: {} ({} Songs) << {}\n",
		std::string(mIndent, ' '),
		album.GetName(),
		am.GetSongCount(),
		FormatDuration(am.GetDuration())		
	);

	mIndent += PrintVisitor::INDENT_WIDTH;

	if (!mStream.good()) throw std::runtime_error(cErrOst);
}

void PrintVisitor::Visit(Collection const& collection)
{
	AccumulateVisitor am;
	collection.Accept(am);

	mStream << std::format("{}Collection: {} ({} Songs) << {}\n",
		std::string(mIndent, ' '),
		collection.GetName(),
		am.GetSongCount(),
		FormatDuration(am.GetDuration())
	);

	mIndent += PrintVisitor::INDENT_WIDTH;

	if (!mStream.good()) throw std::runtime_error(cErrOst);
}

void PrintVisitor::Leave(Album const& album)
{
	assert(mIndent >= INDENT_WIDTH);
	mIndent -= PrintVisitor::INDENT_WIDTH;
}

void PrintVisitor::Leave(Collection const& collection)
{
	assert(mIndent >= INDENT_WIDTH);
	mIndent -= PrintVisitor::INDENT_WIDTH;
}

std::string PrintVisitor::FormatDuration(size_t const duration)
{
	static size_t const cSecondsPerMinute = 60;

	return std::format("{:02}:{:02}", duration / cSecondsPerMinute, duration % cSecondsPerMinute);
}
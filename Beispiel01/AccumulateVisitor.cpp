#include "AccumulateVisitor.h"

void AccumulateVisitor::Visit(Song const& song)
{
	mDuration += song.GetDuration();
	mSongCount++;
}

void AccumulateVisitor::Visit(Album const& album)
{}

void AccumulateVisitor::Visit(Collection const& collection)
{}

void AccumulateVisitor::Leave(Album const& album)
{}

void AccumulateVisitor::Leave(Collection const& collection)
{}

size_t AccumulateVisitor::GetDuration() const
{
	return mDuration;
}

size_t AccumulateVisitor::GetSongCount() const
{
	return mSongCount;
}

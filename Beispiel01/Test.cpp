#include "gtest/gtest.h"

#include <vld.h>
#include "Song.h"

#include "AccumulateVisitor.h"

using namespace std;

TEST(Song, CTor) {
	Song const s("Hells Bells", 300);
	
	EXPECT_EQ(s.GetName(), "Hells Bells");
	EXPECT_EQ(s.GetDuration(), 300);

	EXPECT_EQ(s.GetArtist(), "unknown artist");
	EXPECT_EQ(s.GetAlbumName(), "unknown album");

	AccumulateVisitor visitor;

	s.Accept(visitor);

	EXPECT_EQ(visitor.GetSongCount(), 1);
	EXPECT_EQ(visitor.GetDuration(), 300);
	
}
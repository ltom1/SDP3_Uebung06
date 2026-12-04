#include "gtest/gtest.h"

#include <vld.h>
#include "Song.h"

#include "AccumulateVisitor.h"

using namespace std;

TEST(AccumulateVisitor, Test)
{
	Song::SPtr s1 = make_shared<Song>("Hells Bells", 312);
	Album::SPtr alb = make_shared<Album>("Back In Black", "AC/DC");
	Collection::SPtr coll = make_shared<Collection>("Best of WaWi");

	AccumulateVisitor songVisitor;
	AccumulateVisitor albVisitor;
	AccumulateVisitor collVisitor;

	songVisitor.Visit(*s1);
	EXPECT_EQ(songVisitor.GetSongCount(), 1);
	EXPECT_EQ(songVisitor.GetDuration(), 312);


	albVisitor.Visit(*alb); // Does nothing
	albVisitor.Visit(*coll); // Does nothing

}

/////////////////////////////////////////////////////////////////////////////

TEST(Song, CTor) {
	Song const s("Hells Bells", 312);
	
	EXPECT_EQ(s.GetName(), "Hells Bells");
	EXPECT_EQ(s.GetDuration(), 312);

	EXPECT_EQ(s.GetArtist(), "unknown artist");
	EXPECT_EQ(s.GetAlbumName(), "unknown album");

	AccumulateVisitor visitor;

	s.Accept(visitor);

	EXPECT_EQ(visitor.GetSongCount(), 1);
	EXPECT_EQ(visitor.GetDuration(), 312);
	
}

TEST(Song, Construct)
{
	Album::SPtr alb = make_shared<Album>("Back In Black", "AC/DC");
	Song::SPtr s = Song::Construct("Hells Bells", 312, alb);

	EXPECT_EQ(s->GetName(), "Hells Bells");
	EXPECT_EQ(s->GetDuration(), 312);

	EXPECT_EQ(s->GetArtist(), "AC/DC");
	EXPECT_EQ(s->GetAlbumName(), "Back In Black");

	AccumulateVisitor visitor;

	s->Accept(visitor);

	EXPECT_EQ(visitor.GetSongCount(), 1);
	EXPECT_EQ(visitor.GetDuration(), 312);
}

/////////////////////////////////////////////////////////////////////////////

TEST(Album, Empty)
{
	Album::SPtr alb = make_shared<Album>("Back In Black", "AC/DC");

	EXPECT_EQ(alb->GetName(), "Back In Black");
	EXPECT_EQ(alb->GetArtist(), "AC/DC");
	EXPECT_EQ(alb->GetSongCount(), 0);

	AccumulateVisitor visitor;

	alb->Accept(visitor);

	EXPECT_EQ(visitor.GetSongCount(), 0);
	EXPECT_EQ(visitor.GetDuration(), 0);

}

TEST(Album, WithSongs)
{
	Album::SPtr alb = make_shared<Album>("Back In Black", "AC/DC");
	Song::SPtr s1 = Song::Construct("Hells Bells", 312, alb);
	Song::SPtr s2 = Song::Construct("Shoot To Thrill", 318, alb);
	Song::SPtr s3 = Song::Construct("What Do You Do for Money Honey", 215, alb);
	Song::SPtr s4 = Song::Construct("Givin the Dog a Bone", 212, alb);
	Song::SPtr s5 = Song::Construct("Let Me Put Yout Love Into You", 265, alb);
	Song::SPtr s6 = Song::Construct("Back In Black", 265, alb);

	EXPECT_EQ(alb->GetName(), "Back In Black");
	EXPECT_EQ(alb->GetArtist(), "AC/DC");
	EXPECT_EQ(alb->GetSongCount(), 6);

	AccumulateVisitor visitor;

	alb->Accept(visitor);

	EXPECT_EQ(visitor.GetSongCount(), alb->GetSongCount());
	EXPECT_EQ(visitor.GetDuration(), 1587);

}

/////////////////////////////////////////////////////////////////////////////

TEST(Collection, Empty)
{
	Collection::SPtr coll1 = make_shared<Collection>("Best of WaWi");

	EXPECT_EQ(coll1->GetName(), "Best of WaWi");

	AccumulateVisitor visitor1;
	AccumulateVisitor visitor2;
	AccumulateVisitor visitor3;
	AccumulateVisitor visitor4;

	coll1->Accept(visitor1);

	EXPECT_EQ(visitor1.GetSongCount(), 0);
	EXPECT_EQ(visitor1.GetDuration(), 0);


	Collection::SPtr coll2 = make_shared<Collection>("Bomboclat");

	coll1->Add(coll2); // Add another Collection to te Collection
	
	coll1->Accept(visitor2);

	EXPECT_EQ(visitor2.GetSongCount(), 0);
	EXPECT_EQ(visitor2.GetDuration(), 0);


	Album::SPtr alb = make_shared<Album>("Back In Black", "AC/DC");

	coll1->Add(alb); // Add an empty Album to Collection
	coll1->Accept(visitor3);

	EXPECT_EQ(visitor3.GetSongCount(), 0);
	EXPECT_EQ(visitor3.GetDuration(), 0);

	Song::SPtr song = make_shared<Song>("pogeonplops", 84);

	coll1->Add(song); // Add a Song to Collection
	coll1->Accept(visitor4);

	EXPECT_EQ(visitor4.GetSongCount(), 1);
	EXPECT_EQ(visitor4.GetDuration(), 84);

}

TEST(Collection, WithElements)
{
	Collection::SPtr coll1 = make_shared<Collection>("Best of WaWi");

	EXPECT_EQ(coll1->GetName(), "Best of WaWi");

	Album::SPtr alb = make_shared<Album>("Back In Black", "AC/DC"); // Make Album with Songs
	Song::SPtr s1 = Song::Construct("Hells Bells", 312, alb);
	Song::SPtr s2 = Song::Construct("Shoot To Thrill", 318, alb);
	Song::SPtr s3 = Song::Construct("What Do You Do for Money Honey", 215, alb);
	Song::SPtr s4 = Song::Construct("Givin the Dog a Bone", 212, alb);
	Song::SPtr s5 = Song::Construct("Let Me Put Yout Love Into You", 265, alb);
	Song::SPtr s6 = Song::Construct("Back In Black", 265, alb);

	Song::SPtr song = make_shared<Song>("pogeonplops", 84); // Alone Song

	Collection::SPtr coll2 = make_shared<Collection>("Guade Scheibn"); // Subcollection with Songs
	coll2->Add(s1);
	coll2->Add(s6);


	coll1->Add(alb);
	coll1->Add(song);
	coll1->Add(coll2);
	coll1->Add(s2);

	AccumulateVisitor visitor;
	coll1->Accept(visitor);
	EXPECT_EQ(visitor.GetSongCount(), 6+1+2+1);
	EXPECT_EQ(visitor.GetDuration(), 1587+84+312+265+318);

}
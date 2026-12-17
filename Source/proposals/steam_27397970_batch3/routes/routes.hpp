#pragma once

#include "steam_callbacks.hpp"

namespace steam_routes
{
using steam_callbacks::CandidateTest;
using steam_callbacks::SelectionRow;
using steam_callbacks::scanDeck;
using steam_callbacks::scanGraveyard;

// Names refer to representative registered keys. The local parameter
// is shared across calls and a scanner may change it before the next visit.
extern "C"
{
int scanBanished(int, int, int, CandidateTest, int*, unsigned, int) noexcept;
int scanExtraDeck(int, int, int, CandidateTest, int*, unsigned, int) noexcept;

int filterRouteRow5775(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow7254(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow7449(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterVisitRow20537(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow9498(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow10426(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow10568(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow10820(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow11177(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow11188(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow11594(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow12360(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow13478(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow13517(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow13557(int, int, int, int, const SelectionCard*, const int*) noexcept;
int differentSelectionKey(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow13778(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow13789(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow13794(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow14416(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow14566(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow14606(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow14872(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow15032(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterDeckRow15247(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow15540(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow15549(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow15586(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow16019(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow16421(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteGraveyardRow17171(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteDeckRow17171(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow17187(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow17807(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow18191(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow19221(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow19914(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow20801(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow21217(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow21472(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow21483(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow23519(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow24434(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterRouteRow24435(int, int, int, int, const SelectionCard*, const int*) noexcept;

int routeDeckAndGraveyardRow3518(const SelectionRow* row, int player, unsigned short value) noexcept;
int routeGraveyardRow4857(const SelectionRow* row, int player, unsigned short value) noexcept;
int routeDeckAndGraveyardRow4745(const SelectionRow* row, int player, unsigned short value) noexcept;
int routeGraveyardRow5775(const SelectionRow* row, int player, int) noexcept;
int routeBanishedRow6941(const SelectionRow* row, int player, unsigned short value) noexcept;
int routeGraveyardRow7010(const SelectionRow* row, int player, unsigned short value) noexcept;
int routeGraveyardRow7254(const SelectionRow* row, int player, int) noexcept;
int routeBanishedRow7449(const SelectionRow* row, int player, unsigned char value) noexcept;
int routeGraveyardRow3493(const SelectionRow* row, int player, int) noexcept;
int routeBanishedRow9498(const SelectionRow* row, int player, int value) noexcept;
int routeGraveyardAndBanishedRow9606(const SelectionRow* row, int player, unsigned short value) noexcept;
int routeGraveyardRow10203(const SelectionRow* row, int player, unsigned short value) noexcept;
int routeDeckRow10426(const SelectionRow* row, int player, int value) noexcept;
int routeGraveyardAndBanishedRow10568(const SelectionRow* row, int player, int) noexcept;
int routeGraveyardAndBanishedRow10799(const SelectionRow* row, int player, unsigned short value) noexcept;
int routeGraveyardRow10820(const SelectionRow* row, int player, int value) noexcept;
int routeGraveyardRow11177(const SelectionRow* row, int player, int) noexcept;
int routeGraveyardRow11188(const SelectionRow* row, int player, int value) noexcept;
int routeGraveyardRow11416(const SelectionRow* row, int player, int) noexcept;
int routeGraveyardAndBanishedRow11594(const SelectionRow* row, int player, int value) noexcept;
int routeGraveyardAndBanishedRow11852(const SelectionRow* row, int player, int) noexcept;
int routeGraveyardRow12074(const SelectionRow* row, int player, unsigned short value) noexcept;
int routeGraveyardRow12126(const SelectionRow* row, int player, int value) noexcept;
int routeGraveyardRow12360(const SelectionRow* row, int player, int) noexcept;
int routeDeckAndGraveyardRow13478(const SelectionRow* row, int player, unsigned short value) noexcept;
int routeDeckAndGraveyardRow13517(const SelectionRow* row, int player, int value) noexcept;
int routeDeckAndGraveyardRow13557(const SelectionRow* row, int player, int value) noexcept;
int routeGraveyardAndBanishedRow13667(const SelectionRow* row, int player, unsigned short value) noexcept;
int routeDeckAndGraveyardRow13723(const SelectionRow* row, int player, unsigned short value) noexcept;
int routeDeckAndExtraDeckRow13778(const SelectionRow* row, int player, int value) noexcept;
int routeDeckAndGraveyardRow13789(const SelectionRow* row, int player, unsigned short value) noexcept;
int routeGraveyardRow13794(const SelectionRow* row, int player, int) noexcept;
int routeDeckAndGraveyardRow14140(const SelectionRow* row, int player, unsigned short value) noexcept;
int routeGraveyardRow14384(const SelectionRow* row, int player, int value) noexcept;
int routeGraveyardRow14416(const SelectionRow* row, int player, int) noexcept;
int routeExtraDeckAndGraveyardRow14566(const SelectionRow* row, int player, unsigned short value) noexcept;
int routeGraveyardRow14606(const SelectionRow* row, int player, int) noexcept;
int routeGraveyardAndBanishedRow14872(const SelectionRow* row, int player, int value) noexcept;
int routeGraveyardAndBanishedRow15032(const SelectionRow* row, int player, int value) noexcept;
int routeGraveyardAndBanishedRow15249(const SelectionRow* row, int player, int value) noexcept;
int routeDeckAndGraveyardRow15539(const SelectionRow* row, int player, unsigned value) noexcept;
int routeDeckAndGraveyardRow15540(const SelectionRow* row, int player, int) noexcept;
int routeGraveyardAndBanishedRow15549(const SelectionRow* row, int player, int value) noexcept;
int routeGraveyardRow15586(const SelectionRow* row, int player, int) noexcept;
int routeGraveyardAndBanishedRow16019(const SelectionRow* row, int player, int value) noexcept;
int routeGraveyardAndBanishedRow16039(const SelectionRow* row, int player, unsigned short value) noexcept;
int routeDeckAndExtraDeckRow16421(const SelectionRow* row, int player, int value) noexcept;
int routeGraveyardRow17171(const SelectionRow* row, int player, int) noexcept;
int routeDeckAndExtraDeckRow17171(const SelectionRow* row, int player, unsigned short value) noexcept;
int routeGraveyardRow17187(const SelectionRow* row, int player, int) noexcept;
int routeGraveyardRow17762(const SelectionRow* row, int player, int) noexcept;
int routeGraveyardAndBanishedRow17807(const SelectionRow* row, int player, int value) noexcept;
int routeBanishedRow18158(const SelectionRow* row, int player, int) noexcept;
int routeBanishedRow18191(const SelectionRow* row, int player, int) noexcept;
int routeGraveyardAndBanishedRow18313(const SelectionRow* row, int player, unsigned short value) noexcept;
int routeGraveyardRow19221(const SelectionRow* row, int player, int value) noexcept;
int routeGraveyardAndBanishedRow19623(const SelectionRow* row, int player, int value) noexcept;
int routeGraveyardRow19914(const SelectionRow* row, int player, unsigned short value) noexcept;
int routeGraveyardRow20801(const SelectionRow* row, int player, int) noexcept;
int routeDeckAndExtraDeckRow21217(const SelectionRow* row, int player, int value) noexcept;
int routeDeckAndGraveyardRow21472(const SelectionRow* row, int player, unsigned short value) noexcept;
int routeGraveyardAndBanishedRow21483(const SelectionRow* row, int player, int) noexcept;
int routeGraveyardAndBanishedRow23519(const SelectionRow* row, int player, int) noexcept;
int routeBanishedRow24434(const SelectionRow* row, int player, unsigned short value) noexcept;
int routeGraveyardAndBanishedRow24435(const SelectionRow* row, int player, unsigned short value) noexcept;
}
}

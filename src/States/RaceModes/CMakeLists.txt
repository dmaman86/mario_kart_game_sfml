target_sources(test_mario_kart PRIVATE "RaceStatesBase.cpp"
                                        "TimeRace.cpp"
                                        "CoinRace.cpp"
										"DriftKingRace.cpp")
# OnlineRace.cpp is intentionally excluded: it needs a Services/Firebase
# backend that no longer exists. Deferred along with the online race feature -
# kept in the tree for reference, not compiled.
target_sources(test_mario_kart PRIVATE "CareerMenu.cpp"
	                                   "CareerState.cpp"
									   "GarageState.cpp"
		                               "GetDataState.cpp"
									   "helpState.cpp"
									   "HostState.cpp"
									   "MenuState.cpp"
		                               "SettingsState.cpp"
                                       "StateOfMenu.cpp"
							           "WelcomeState.cpp")
# ShowUsersDataBase.cpp is intentionally excluded: it is online-only UI
# (Firebase backend) and the online race feature is deferred - kept in the
# tree for reference, not compiled.

add_subdirectory(RaceModes)
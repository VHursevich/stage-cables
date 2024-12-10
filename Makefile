CXXFLAGS = -Wall -Wextra -pedantic -std=c++17 -O2

stage-cables: layout.cpp floor.hpp topology.hpp drawing.hpp cuts.hpp
	$(CXX) $(CXXFLAGS) layout.cpp -o $@

check: test.cpp wiring.hpp
	$(CXX) $(CXXFLAGS) test.cpp -o $@

test-routes: test_routes.cpp floor.hpp topology.hpp cuts.hpp
	$(CXX) $(CXXFLAGS) test_routes.cpp -o $@

.PHONY: test demo
demo: stage-cables
	./stage-cables tree 30 2 < venue.txt
	./stage-cables A 30 2 < venue.txt

test: check test-routes stage-cables
	./check
	./test-routes
	./stage-cables A 30 2 --svg < venue.txt | cmp run-sheet.svg -
	python3 test_cli.py

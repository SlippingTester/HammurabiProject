#pragma once

struct ResourcesData
{
	int people = 100;
	int wheat = 2800;
	int fields = 1000;
	int field_price = 0;

	int arrived_people = 0;
	int starved = 0;
	bool is_plague = false;

	int harvested_wheat = 0;
	int harvested_per_field = 0;
	int destroyed_wheat = 0;

	double starved_percent_sum = 0.0;
	int year = 1;

};
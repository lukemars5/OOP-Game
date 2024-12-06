#pragma once
#include <chrono>
#include <vector>
#include <fstream>
#include <iostream>

using namespace std::literals;

constexpr unsigned int iterations{ 500u };

class Timer
{
private:
	std::chrono::time_point<std::chrono::high_resolution_clock> m_start;
	std::chrono::time_point<std::chrono::high_resolution_clock> m_end;
	std::vector<std::chrono::nanoseconds> m_times{};

public:
	Timer()
	{
		m_times.reserve(iterations);
	}

	void start()
	{
		m_start = std::chrono::high_resolution_clock::now();
	}

	void stop()
	{
		m_end = std::chrono::high_resolution_clock::now();

		m_times.emplace_back(m_end - m_start);
	}

	void clear()
	{
		m_times.clear();
	}

	long long get_total_time_ns()
	{
		long long total_time{};
		for (int i = 0; i < m_times.size(); i++)
		{
			total_time += m_times[i].count();
		}

		return total_time;
	}

	/// <returns>Average time in nanoseconds</returns>
	long long get_average_time()
	{
		return get_total_time_ns() / m_times.size();
	}

	/// <returns>Fastest time in nanoseconds</returns>
	long long get_min_time()
	{
		long long min_time{ LLONG_MAX };
		for (int i = 0; i < iterations; i++)
		{
			if (m_times[i].count() < min_time)
			{
				min_time = m_times[i].count();
			}
		}

		return min_time;
	}

	/// <returns>Slowest time in nanoseconds</returns>
	long long get_max_time()
	{
		long long max_time{ 0 };
		for (int i = 0; i < iterations; i++)
		{
			if (m_times[i].count() > max_time)
			{
				max_time = m_times[i].count();
			}
		}

		return max_time;
	}

	size_t get_times_size() const
	{
		return m_times.size();
	}

	void write_to_file(std::string test_name)
	{
		bool can_print_all{ true };
		if (m_times.size() > 10000)
		{
			std::cout << "Error: Full results too large to write\n";
			can_print_all = false;
		}

		std::fstream file;
		file.open(test_name + "_times.csv", std::ios::out);
		file << "frame,time(ns)\n";

		if (can_print_all)
		{
			for (int i = 0; i < m_times.size(); i++)
			{
				file << i << "," << m_times[i].count() << '\n';
			}
		}
		else
		{
			for (int i = 0; i < 10000; i++)
			{
				file << i << "," << m_times[i].count() << '\n';
			}
		}

		file.close();
	}
};
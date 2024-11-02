#pragma once
#include <chrono>
#include <vector>
#include <fstream>
#include <iostream>

using namespace std::literals;

constexpr unsigned int iterations{ 100 };
class Timer
{
protected:
	std::chrono::time_point<std::chrono::high_resolution_clock> m_start;
	std::chrono::time_point<std::chrono::high_resolution_clock> m_end;
	std::chrono::nanoseconds m_elapsed{};

public:
	void start()
	{
		m_start = std::chrono::high_resolution_clock::now();
	}

	void stop()
	{
		m_end = std::chrono::high_resolution_clock::now();
		m_elapsed = m_end - m_start;
	}

	auto get_elapsed()
	{
		return m_elapsed;
	}

	/// <returns>Elapsed time in nanoseconds</returns>
	long long get_elapsed_ns() const
	{
		return m_elapsed.count();
	}

	/// <returns>Elapsed time in milliseconds</returns>
	long long get_elapsed_ms() const
	{
		return m_elapsed.count() * 1e-6;
	}

	/// <returns>Elapsed time in seconds</returns>
	float get_elapsed_s() const
	{
		return m_elapsed.count() * 1e-9;
	}
};

class AverageTimer : public Timer
{
private:
	std::vector<std::chrono::nanoseconds> m_times{};

public:
	AverageTimer()
	{
		m_times.reserve(iterations);
	}

	void stop()
	{
		m_end = std::chrono::high_resolution_clock::now();

		m_times.emplace_back(m_end - m_start);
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
		for (int i = 0; i < m_times.size(); i++)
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
		for (int i = 0; i < m_times.size(); i++)
		{
			if (m_times[i].count() > max_time)
			{
				max_time = m_times[i].count();
			}
		}

		return max_time;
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
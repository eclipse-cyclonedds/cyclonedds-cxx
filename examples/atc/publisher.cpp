/*
 * Copyright(c) 2006 to 2020 ZettaScale Technology and others
 *
 * This program and the accompanying materials are made available under the
 * terms of the Eclipse Public License v. 2.0 which is available at
 * http://www.eclipse.org/legal/epl-2.0, or the Eclipse Distribution License
 * v. 1.0 which is available at
 * http://www.eclipse.org/org/documents/edl-v10.php.
 *
 * SPDX-License-Identifier: EPL-2.0 OR BSD-3-Clause
 */
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#include "dds/dds.hpp"
#include "ATCDataModel.hpp"

using namespace org::eclipse::cyclonedds;

/* A region of the airspace: its partition and the writer publishing in it. */
struct Region
{
  std::string name;
  dds::pub::DataWriter<ATCDataModule::Flight> writer;
};

static bool has_subscriber(std::vector<Region> &regions)
{
  for (auto &region : regions)
  {
    if (region.writer.publication_matched_status().current_count() > 0)
      return true;
  }
  return false;
}

int main()
{
  const std::vector<std::string> names = {
    "/Europe/Sweden/Gotaland",
    "/Europe/Sweden/Norrland",
    "/Europe/Italy/Sardegna",
    "/Europe/Italy/Lombardia",
    "/Europe/Italy/Sicilia",
    "/Europe/Netherlands/Zeeland",
    "/Europe/Netherlands/Drenthe"
  };
  const int32_t flights_per_region = 5;

  try
  {
    dds::domain::DomainParticipant participant(domain::default_id());

    /* Transient-local durability also delivers the flights that were detected
     * before a subscriber was discovered. */
    dds::topic::qos::TopicQos tqos;
    tqos << dds::core::policy::Reliability::Reliable(dds::core::Duration::from_secs(10))
         << dds::core::policy::Durability::TransientLocal();
    dds::topic::Topic<ATCDataModule::Flight> topic(participant, "FlightData", tqos);

    /* The partition is a QoS of the publisher, so that each region needs a
     * publisher of its own. All regions share the same topic. */
    std::vector<Region> regions;
    for (const auto &name : names)
    {
      dds::pub::qos::PublisherQos pqos;
      pqos << dds::core::policy::Partition(name);
      dds::pub::Publisher publisher(participant, pqos);
      regions.push_back(Region{name,
        dds::pub::DataWriter<ATCDataModule::Flight>(publisher, topic, dds::pub::qos::DataWriterQos(tqos))});
    }

    std::cout << "=== [Radar] Waiting for a subscriber." << std::endl;
    while (!has_subscriber(regions))
      std::this_thread::sleep_for(std::chrono::milliseconds(20));

    int32_t id = 0;
    for (int32_t i = 0; i < flights_per_region; i++)
    {
      for (auto &region : regions)
      {
        const ATCDataModule::Position position(
          static_cast<int16_t>(800 + id), static_cast<int16_t>(20 + id), static_cast<int16_t>(90 + id));
        region.writer.write(ATCDataModule::Flight(id, position, region.name));
        std::cout << "=== [Radar] Detected flight " << id << " in " << region.name << std::endl;
        id++;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
      }
    }
  }
  catch (const dds::core::Exception &e)
  {
    std::cerr << "=== [Radar] Exception: " << e.what() << std::endl;
    return EXIT_FAILURE;
  }

  std::cout << "=== [Radar] Done." << std::endl;
  return EXIT_SUCCESS;
}

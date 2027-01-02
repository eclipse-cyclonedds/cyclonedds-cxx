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
#include <cstdlib>
#include <iostream>
#include <string>

#include "dds/dds.hpp"
#include "ATCDataModel.hpp"

using namespace org::eclipse::cyclonedds;

int main(int argc, char *argv[])
{
  if (argc > 2)
  {
    std::cerr << "Usage: " << argv[0] << " [region]\n"
              << "The region may contain the wildcards * and ?, for example:\n"
              << "  \"*\" (default), \"/Europe/Italy/*\" or \"/Europe/Italy/Sicilia\"" << std::endl;
    return EXIT_FAILURE;
  }
  const std::string region = (argc == 2) ? argv[1] : "*";

  try
  {
    dds::domain::DomainParticipant participant(domain::default_id());

    /* The same QoS as in the publisher, see there. */
    dds::topic::qos::TopicQos tqos;
    tqos << dds::core::policy::Reliability::Reliable(dds::core::Duration::from_secs(10))
         << dds::core::policy::Durability::TransientLocal();
    dds::topic::Topic<ATCDataModule::Flight> topic(participant, "FlightData", tqos);

    /* The subscriber only receives data published in a matching partition. */
    dds::sub::qos::SubscriberQos sqos;
    sqos << dds::core::policy::Partition(region);
    dds::sub::Subscriber subscriber(participant, sqos);
    dds::sub::DataReader<ATCDataModule::Flight> reader(subscriber, topic, dds::sub::qos::DataReaderQos(tqos));

    /* Wake up when flights arrive and when a publisher appears or leaves. */
    dds::core::cond::StatusCondition condition(reader);
    condition.enabled_statuses(
      dds::core::status::StatusMask::data_available() | dds::core::status::StatusMask::subscription_matched());
    dds::core::cond::WaitSet waitset;
    waitset.attach_condition(condition);

    std::cout << "=== [Visualiser] Showing flights in " << region << std::endl;

    bool received = false;
    bool done = false;
    while (!done)
    {
      waitset.wait(dds::core::Duration::from_secs(60));

      /* Check for the publisher leaving before taking the data, so that its
       * last flights are still shown. */
      const bool publisher_left = reader.subscription_matched_status().current_count() == 0;

      const dds::sub::LoanedSamples<ATCDataModule::Flight> samples = reader.take();
      for (const auto &sample : samples)
      {
        /* Samples without valid data only signal a change of the instance
         * state, for example that the writer is gone. */
        if (!sample.info().valid())
          continue;

        const ATCDataModule::Flight &flight = sample.data();
        std::cout << "=== [Visualiser] Flight " << flight.ID()
                  << " at (" << flight.pos().x() << ", " << flight.pos().y() << ", " << flight.pos().z() << ")"
                  << " in " << flight.CurrentRegion() << std::endl;
        received = true;
      }

      done = received && publisher_left;
    }
  }
  catch (const dds::core::TimeoutError &)
  {
    std::cerr << "=== [Visualiser] No flights detected for 60 seconds." << std::endl;
    return EXIT_FAILURE;
  }
  catch (const dds::core::Exception &e)
  {
    std::cerr << "=== [Visualiser] Exception: " << e.what() << std::endl;
    return EXIT_FAILURE;
  }

  std::cout << "=== [Visualiser] Done." << std::endl;
  return EXIT_SUCCESS;
}

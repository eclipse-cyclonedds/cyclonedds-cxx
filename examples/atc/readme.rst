..
   Copyright(c) 2006 to 2022 ZettaScale Technology and others

   This program and the accompanying materials are made available under the
   terms of the Eclipse Public License v. 2.0 which is available at
   http://www.eclipse.org/legal/epl-2.0, or the Eclipse Distribution License
   v. 1.0 which is available at
   http://www.eclipse.org/org/documents/edl-v10.php.

   SPDX-License-Identifier: EPL-2.0 OR BSD-3-Clause

Air Traffic Control
===================

Description
***********

The Air Traffic Control (ATC) example shows how partitions divide a DDS domain into smaller logical groups, and how
wildcards in a partition name give different views on the same data.

Design
******

It consists of 2 units:

- pubATC: a radar system that detects flights in several regions of Europe
- subATC: a flight visualiser that shows the flights in a region, a country or the entire continent

Scenario
********

Each region is a partition, named after the pattern ``/<Continent>/<Country>/<Region>``:

- ``/Europe/Sweden/Gotaland``
- ``/Europe/Sweden/Norrland``
- ``/Europe/Italy/Sardegna``
- ``/Europe/Italy/Lombardia``
- ``/Europe/Italy/Sicilia``
- ``/Europe/Netherlands/Zeeland``
- ``/Europe/Netherlands/Drenthe``

The partition is a QoS setting of the publisher, so **pubATC** creates one publisher and one writer per region. It waits
for a subscriber, and then publishes 5 flights in each region, all on the same topic.

**subATC** creates a single subscriber. Its partition is the optional command line argument, which may contain the
wildcards ``*`` (any number of characters, including ``/``) and ``?`` (a single character). The default is ``*``, which
matches all regions. It stops when the publisher is gone, or when nothing happens for 60 seconds.

Besides the partition, both programs use reliable, transient-local communication, so that a subscriber also receives the
flights that were detected before it was started.

Running the example
*******************

It is recommended that you run pubATC and one or more instances of subATC in separate terminals to avoid mixing the
output. Quote the argument of subATC, because the shell may expand the wildcards otherwise.

- Show all flights: ``./subATC "*"``
- Show the flights in a country: ``./subATC "/Europe/Netherlands/*"``
- Show the flights in a single region: ``./subATC "/Europe/Netherlands/Zeeland"``
- Start the radar system: ``./pubATC``

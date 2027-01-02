// Copyright(c) 2006 to 2021 ZettaScale Technology and others
//
// This program and the accompanying materials are made available under the
// terms of the Eclipse Public License v. 2.0 which is available at
// http://www.eclipse.org/legal/epl-2.0, or the Eclipse Distribution License
// v. 1.0 which is available at
// http://www.eclipse.org/org/documents/edl-v10.php.
//
// SPDX-License-Identifier: EPL-2.0 OR BSD-3-Clause

#include "Util.hpp"
#include "dds/dds.hpp"
#include "dds/ddsc/dds_psmx.h"  //to get DDS_MAX_PSMX_INSTANCES
#include <gtest/gtest.h>

#include <sstream>
#include <string>

using namespace dds::pub::qos;
using namespace dds::sub::qos;
using namespace dds::topic::qos;
using namespace dds::domain::qos;
using namespace dds::core::policy;
using namespace org::eclipse::cyclonedds::core::policy;



/*
 * Just some fantasy policy values that are different than default.
 */
dds::core::ByteSeq nonDefaultByteSeq( 4, 0xAA );

UserData               nonDefaultUserData(nonDefaultByteSeq);
EntityFactory          nonDefaultEntityFactory(false);
TopicData              nonDefaultTopicData(nonDefaultByteSeq);
Durability             nonDefaultDurability(dds::core::policy::DurabilityKind::TRANSIENT_LOCAL);
#ifdef  OMG_DDS_PERSISTENCE_SUPPORT
DurabilityService nonDefaultDurabilityService(dds::core::Duration(10, 10),
                                              dds::core::policy::HistoryKind::KEEP_ALL,
                                              10,  /* depth */
                                              100, /* max_samples */
                                              5,   /* max_instances */
                                              25   /* max_samples_per_instance */);
#endif  // OMG_DDS_PERSISTENCE_SUPPORT
Deadline               nonDefaultDeadline(dds::core::Duration(100, 100));
LatencyBudget          nonDefaultBudget(dds::core::Duration(5));
Liveliness             nonDefaultLiveliness(dds::core::policy::LivelinessKind::MANUAL_BY_PARTICIPANT,
                                            dds::core::Duration(0, 8));
Reliability            nonDefaultReliability(dds::core::policy::ReliabilityKind::RELIABLE,
                                             dds::core::Duration(8, 8));
DestinationOrder       nonDefaultOrder(dds::core::policy::DestinationOrderKind::BY_SOURCE_TIMESTAMP);
History                nonDefaultHistory(dds::core::policy::HistoryKind::KEEP_ALL,
                                         17 /* depth */);
ResourceLimits         nonDefaultResources(200, /* max_samples */
                                           10,  /* max_instances */
                                           50   /* max_samples_per_instance */);
TransportPriority      nonDefaultPriority(19 /* priority */);
Lifespan               nonDefaultLifespan(dds::core::Duration::zero());
Ownership              nonDefaultOwnership(dds::core::policy::OwnershipKind::EXCLUSIVE);
Presentation           nonDefaultPresentation(dds::core::policy::PresentationAccessScopeKind::TOPIC,
                                       true, /* coherent access */
                                       false  /* ordered access */);
Partition              nonDefaultPartition("ExamplePartition");
GroupData              nonDefaultGdata(nonDefaultByteSeq);
#ifdef  OMG_DDS_OWNERSHIP_SUPPORT
OwnershipStrength      nonDefaultStrength(15);
#endif  // OMG_DDS_OWNERSHIP_SUPPORT
WriterDataLifecycle    nonDefaultWdLifecycle(true);
TimeBasedFilter        nonDefaultTbFilter(dds::core::Duration(14, 14));
ReaderDataLifecycle    nonDefaultRdLifecycle(dds::core::Duration(1, 1),
                                             dds::core::Duration(2, 2));
#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
DataRepresentation     nonDefaultRepresentation({dds::core::policy::DataRepresentationId::XCDR1,
                                                 dds::core::policy::DataRepresentationId::XML,
                                                 dds::core::policy::DataRepresentationId::XCDR2});
TypeConsistencyEnforcement nonDefaultTypeConsistencyEnforcement(dds::core::policy::TypeConsistencyKind::ALLOW_TYPE_COERCION, true, true, true, true, true);
#endif //  OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
WriterBatching         nonDefaultWriterBatching(true);
PSMXInstances          nonDefaultPSMXInstances({"some_psmx_name"});
IgnoreLocal            nonDefaultIgnoreLocal(dds::core::policy::IgnoreLocalKind::PROCESS);



/*
 * Temporary policy holders.
 */
UserData            tmpUserData;
EntityFactory       tmpEntityFactory;
TopicData           tmpTopicData;
Durability          tmpDurability;
#ifdef  OMG_DDS_PERSISTENCE_SUPPORT
DurabilityService   tmpDurabilityService;
#endif  // OMG_DDS_PERSISTENCE_SUPPORT
Deadline            tmpDeadline;
LatencyBudget       tmpBudget;
Liveliness          tmpLiveliness;
Reliability         tmpReliability;
DestinationOrder    tmpOrder;
History             tmpHistory;
ResourceLimits      tmpResources;
TransportPriority   tmpPriority;
Lifespan            tmpLifespan;
Ownership           tmpOwnership;
Presentation        tmpPresentation;
Partition           tmpPartition;
GroupData           tmpGdata;
#ifdef  OMG_DDS_OWNERSHIP_SUPPORT
OwnershipStrength   tmpStrength;
#endif  // OMG_DDS_OWNERSHIP_SUPPORT
WriterDataLifecycle tmpWdLifecycle;
TimeBasedFilter     tmpTbFilter;
ReaderDataLifecycle tmpRdLifecycle;
#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
DataRepresentation  tmpRepresentation;
TypeConsistencyEnforcement  tmpEnforcement;
#endif //  OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
WriterBatching      tmpWriterBatching;
PSMXInstances       tmpPSMXInstances;
IgnoreLocal         tmpIgnoreLocal;

TEST(Qos, DomainParticipant)
{
    DomainParticipantQos dpQosDefault;

    /* Get non-default QoSses in different ways. */
    DomainParticipantQos dpQosShifted;
    dpQosShifted << nonDefaultEntityFactory
                 << nonDefaultUserData;
    DomainParticipantQos dpQosConstructed(dpQosShifted);
    DomainParticipantQos dpQosAssigned;
    dpQosAssigned = dpQosShifted;

    /* Compare the QoSses. */
    ASSERT_NE(dpQosDefault, dpQosShifted);
    ASSERT_NE(dpQosDefault, dpQosAssigned);
    ASSERT_NE(dpQosDefault, dpQosConstructed);
    ASSERT_EQ(dpQosShifted, dpQosConstructed);
    ASSERT_EQ(dpQosShifted, dpQosAssigned);

    /* Compare the Policies (getting them in different ways). */
    dpQosShifted >> tmpUserData;
    dpQosShifted >> tmpEntityFactory;
    ASSERT_EQ(nonDefaultUserData,      tmpUserData);
    ASSERT_EQ(nonDefaultEntityFactory, tmpEntityFactory);

    ASSERT_EQ(nonDefaultUserData,      dpQosConstructed.policy<UserData>());
    ASSERT_EQ(nonDefaultEntityFactory, dpQosConstructed.policy<EntityFactory>());
}

TEST(Qos, Topic)
{
    TopicQos tQosDefault;

    /* Get non-default QoSses in different ways. */
    TopicQos tQosShifted;
    tQosShifted << nonDefaultTopicData
                << nonDefaultDurability
#ifdef  OMG_DDS_PERSISTENCE_SUPPORT
                << nonDefaultDurabilityService
#endif  // OMG_DDS_PERSISTENCE_SUPPORT
                << nonDefaultDeadline
                << nonDefaultBudget
                << nonDefaultLiveliness
                << nonDefaultReliability
                << nonDefaultOrder
                << nonDefaultHistory
                << nonDefaultResources
                << nonDefaultPriority
                << nonDefaultLifespan
                << nonDefaultOwnership
#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
                << nonDefaultRepresentation
                << nonDefaultTypeConsistencyEnforcement
#endif //  OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
                ;
    TopicQos tQosConstructed(tQosShifted);
    TopicQos tQosAssigned;
    tQosAssigned = tQosShifted;

    /* Compare the QoSses. */
    ASSERT_NE(tQosDefault, tQosShifted);
    ASSERT_NE(tQosDefault, tQosAssigned);
    ASSERT_NE(tQosDefault, tQosConstructed);
    ASSERT_EQ(tQosShifted, tQosConstructed);
    ASSERT_EQ(tQosShifted, tQosAssigned);

    /* Compare the Policies (getting them in different ways). */
    tQosShifted >> tmpTopicData;
    tQosShifted >> tmpDurability;
    tQosShifted >> tmpDeadline;
    tQosShifted >> tmpBudget;
    tQosShifted >> tmpLiveliness;
    tQosShifted >> tmpReliability;
    tQosShifted >> tmpOrder;
    tQosShifted >> tmpHistory;
    tQosShifted >> tmpResources;
    tQosShifted >> tmpPriority;
    tQosShifted >> tmpLifespan;
    tQosShifted >> tmpOwnership;
#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
    tQosShifted >> tmpRepresentation;
    tQosShifted >> tmpEnforcement;
#endif //  OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
    ASSERT_EQ(nonDefaultTopicData,   tmpTopicData);
    ASSERT_EQ(nonDefaultDurability,  tmpDurability);
    ASSERT_EQ(nonDefaultDeadline,    tmpDeadline);
    ASSERT_EQ(nonDefaultBudget,      tmpBudget);
    ASSERT_EQ(nonDefaultLiveliness,  tmpLiveliness);
    ASSERT_EQ(nonDefaultReliability, tmpReliability);
    ASSERT_EQ(nonDefaultOrder,       tmpOrder);
    ASSERT_EQ(nonDefaultHistory,     tmpHistory);
    ASSERT_EQ(nonDefaultResources,   tmpResources);
    ASSERT_EQ(nonDefaultPriority,    tmpPriority);
    ASSERT_EQ(nonDefaultLifespan,    tmpLifespan);
    ASSERT_EQ(nonDefaultOwnership,   tmpOwnership);
#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
    ASSERT_EQ(nonDefaultRepresentation, tmpRepresentation);
    ASSERT_EQ(nonDefaultTypeConsistencyEnforcement, tmpEnforcement);
#endif //  OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT

    ASSERT_EQ(nonDefaultTopicData,   tQosConstructed.policy<TopicData>());
    ASSERT_EQ(nonDefaultDurability,  tQosConstructed.policy<Durability>());
    ASSERT_EQ(nonDefaultDeadline,    tQosConstructed.policy<Deadline>());
    ASSERT_EQ(nonDefaultBudget,      tQosConstructed.policy<LatencyBudget>());
    ASSERT_EQ(nonDefaultLiveliness,  tQosConstructed.policy<Liveliness>());
    ASSERT_EQ(nonDefaultReliability, tQosConstructed.policy<Reliability>());
    ASSERT_EQ(nonDefaultOrder,       tQosConstructed.policy<DestinationOrder>());
    ASSERT_EQ(nonDefaultHistory,     tQosConstructed.policy<History>());
    ASSERT_EQ(nonDefaultResources,   tQosConstructed.policy<ResourceLimits>());
    ASSERT_EQ(nonDefaultPriority,    tQosConstructed.policy<TransportPriority>());
    ASSERT_EQ(nonDefaultLifespan,    tQosConstructed.policy<Lifespan>());
    ASSERT_EQ(nonDefaultOwnership,   tQosConstructed.policy<Ownership>());
#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
    ASSERT_EQ(nonDefaultRepresentation, tQosConstructed.policy<DataRepresentation>());
    ASSERT_EQ(nonDefaultTypeConsistencyEnforcement, tQosConstructed.policy<TypeConsistencyEnforcement>());
#endif //  OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT

#ifdef  OMG_DDS_PERSISTENCE_SUPPORT
    tQosShifted >> tmpDurabilityService;
    ASSERT_EQ(nonDefaultDurabilityService, tmpDurabilityService);
    ASSERT_EQ(nonDefaultDurabilityService, tQosConstructed.policy<dds::core::policy::DurabilityService>());
#endif  // OMG_DDS_PERSISTENCE_SUPPORT
}

TEST(Qos, Publisher)
{
    PublisherQos pQosDefault;

    /* Get non-default QoSses in different ways. */
    PublisherQos pQosShifted;
    pQosShifted << nonDefaultEntityFactory
                << nonDefaultPresentation
                << nonDefaultPartition
                << nonDefaultGdata;
    PublisherQos pQosConstructed(pQosShifted);
    PublisherQos pQosAssigned;
    pQosAssigned = pQosShifted;

    /* Compare the QoSses. */
    ASSERT_NE(pQosDefault, pQosShifted);
    ASSERT_NE(pQosDefault, pQosAssigned);
    ASSERT_NE(pQosDefault, pQosConstructed);
    ASSERT_EQ(pQosShifted, pQosConstructed);
    ASSERT_EQ(pQosShifted, pQosAssigned);

    /* Compare the Policies (getting them in different ways). */
    pQosShifted >> tmpEntityFactory;
    pQosShifted >> tmpPresentation;
    pQosShifted >> tmpPartition;
    pQosShifted >> tmpGdata;
    ASSERT_EQ(nonDefaultEntityFactory, tmpEntityFactory);
    ASSERT_EQ(nonDefaultPresentation,  tmpPresentation);
    ASSERT_EQ(nonDefaultPartition,     tmpPartition);
    ASSERT_EQ(nonDefaultGdata,         tmpGdata);

    ASSERT_EQ(nonDefaultEntityFactory, pQosConstructed.policy<EntityFactory>());
    ASSERT_EQ(nonDefaultPresentation,  pQosConstructed.policy<Presentation>());
    ASSERT_EQ(nonDefaultPartition,     pQosConstructed.policy<Partition>());
    ASSERT_EQ(nonDefaultGdata,         pQosConstructed.policy<GroupData>());
}

TEST(Qos, Subscriber)
{
    SubscriberQos sQosDefault;

    /* Get non-default QoSses in different ways. */
    SubscriberQos sQosShifted;
    sQosShifted << nonDefaultEntityFactory
                << nonDefaultPresentation
                << nonDefaultPartition
                << nonDefaultGdata;
    SubscriberQos sQosConstructed(sQosShifted);
    SubscriberQos sQosAssigned;
    sQosAssigned = sQosShifted;

    /* Compare the QoSses. */
    ASSERT_NE(sQosDefault, sQosShifted);
    ASSERT_NE(sQosDefault, sQosAssigned);
    ASSERT_NE(sQosDefault, sQosConstructed);
    ASSERT_EQ(sQosShifted, sQosConstructed);
    ASSERT_EQ(sQosShifted, sQosAssigned);

    /* Compare the Policies (getting them in different ways). */
    sQosShifted >> tmpEntityFactory;
    sQosShifted >> tmpPresentation;
    sQosShifted >> tmpPartition;
    sQosShifted >> tmpGdata;
    ASSERT_EQ(nonDefaultEntityFactory, tmpEntityFactory);
    ASSERT_EQ(nonDefaultPresentation,  tmpPresentation);
    ASSERT_EQ(nonDefaultPartition,     tmpPartition);
    ASSERT_EQ(nonDefaultGdata,         tmpGdata);

    ASSERT_EQ(nonDefaultEntityFactory, sQosConstructed.policy<EntityFactory>());
    ASSERT_EQ(nonDefaultPresentation,  sQosConstructed.policy<Presentation>());
    ASSERT_EQ(nonDefaultPartition,     sQosConstructed.policy<Partition>());
    ASSERT_EQ(nonDefaultGdata,         sQosConstructed.policy<GroupData>());
}

TEST(Qos, DataWriter)
{
    DataWriterQos dwQosDefault;

    TopicQos tQosShifted;
    tQosShifted << nonDefaultTopicData
                << nonDefaultDurability
#ifdef  OMG_DDS_PERSISTENCE_SUPPORT
                << nonDefaultDurabilityService
#endif  // OMG_DDS_PERSISTENCE_SUPPORT
                << nonDefaultDeadline
                << nonDefaultBudget
                << nonDefaultLiveliness
                << nonDefaultReliability
                << nonDefaultOrder
                << nonDefaultHistory
                << nonDefaultResources
                << nonDefaultPriority
                << nonDefaultLifespan
                << nonDefaultOwnership
#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
                << nonDefaultRepresentation
                << nonDefaultTypeConsistencyEnforcement
#endif //  OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
                  ;

    /* Get non-default QoSses in different ways. */
    DataWriterQos dwQosShifted;
    dwQosShifted << nonDefaultUserData
                 << nonDefaultDurability
#ifdef  OMG_DDS_PERSISTENCE_SUPPORT
                 << nonDefaultDurabilityService
#endif  // OMG_DDS_PERSISTENCE_SUPPORT
                 << nonDefaultDeadline
                 << nonDefaultBudget
                 << nonDefaultLiveliness
                 << nonDefaultReliability
                 << nonDefaultOrder
                 << nonDefaultHistory
                 << nonDefaultResources
                 << nonDefaultPriority
                 << nonDefaultLifespan
                 << nonDefaultOwnership
#ifdef  OMG_DDS_OWNERSHIP_SUPPORT
                 << nonDefaultStrength
#endif  // OMG_DDS_OWNERSHIP_SUPPORT
                 << nonDefaultWdLifecycle
#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
                 << nonDefaultRepresentation
                 << nonDefaultTypeConsistencyEnforcement
#endif //  OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
                 << nonDefaultWriterBatching
                 << nonDefaultPSMXInstances
                 << nonDefaultIgnoreLocal
                 ;
    DataWriterQos dwQosWConstructed(dwQosShifted);
    DataWriterQos dwQosWAssigned1 = dwQosShifted; /* Actually calls copy constructor. */
    DataWriterQos dwQosWAssigned2;
    DataWriterQos dwQosTConstructed(tQosShifted);
    DataWriterQos dwQosTAssigned1 = tQosShifted; /* Actually calls copy constructor. */
    DataWriterQos dwQosTAssigned2;
    dwQosWAssigned2 = dwQosShifted;
    dwQosTAssigned2 = tQosShifted;
    dwQosTConstructed << nonDefaultWriterBatching;  /* Necessary, since the TopicQos does not have the WriterBatching QoSPolicy. */
    dwQosTAssigned1 << nonDefaultWriterBatching;  /* Necessary, since the TopicQos does not have the WriterBatching QoSPolicy. */
    dwQosTAssigned2 << nonDefaultWriterBatching;  /* Necessary, since the TopicQos does not have the WriterBatching QoSPolicy. */

    /* Compare the QoSses. */
    ASSERT_NE(dwQosDefault,      dwQosWConstructed);
    ASSERT_NE(dwQosDefault,      dwQosWAssigned1);
    ASSERT_NE(dwQosDefault,      dwQosWAssigned2);
    ASSERT_NE(dwQosDefault,      dwQosTConstructed);
    ASSERT_NE(dwQosDefault,      dwQosTAssigned1);
    ASSERT_NE(dwQosDefault,      dwQosTAssigned2);
    ASSERT_NE(dwQosWConstructed, dwQosTConstructed);
    ASSERT_EQ(dwQosWConstructed, dwQosWAssigned2);
    ASSERT_EQ(dwQosWAssigned1,   dwQosWAssigned2);
    ASSERT_EQ(dwQosTConstructed, dwQosTAssigned2);
    ASSERT_EQ(dwQosTAssigned1,   dwQosTAssigned2);

    /* Compare the Policies (getting them in different ways). */
    dwQosShifted >> tmpUserData;
    dwQosShifted >> tmpDurability;
#ifdef  OMG_DDS_PERSISTENCE_SUPPORT
    dwQosShifted >> tmpDurabilityService;
#endif  // OMG_DDS_PERSISTENCE_SUPPORT
    dwQosShifted >> tmpDeadline;
    dwQosShifted >> tmpBudget;
    dwQosShifted >> tmpLiveliness;
    dwQosShifted >> tmpReliability;
    dwQosShifted >> tmpOrder;
    dwQosShifted >> tmpHistory;
    dwQosShifted >> tmpResources;
    dwQosShifted >> tmpPriority;
    dwQosShifted >> tmpLifespan;
    dwQosShifted >> tmpOwnership;
    dwQosShifted >> tmpWdLifecycle;
#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
    dwQosShifted >> tmpRepresentation;
    dwQosShifted >> tmpEnforcement;
#endif //  OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
    dwQosShifted >> tmpWriterBatching;
    dwQosShifted >> tmpPSMXInstances;
    dwQosShifted >> tmpIgnoreLocal;
    ASSERT_EQ(nonDefaultUserData,    tmpUserData);
    ASSERT_EQ(nonDefaultDurability,  tmpDurability);
#ifdef  OMG_DDS_PERSISTENCE_SUPPORT
    ASSERT_EQ(nonDefaultDurabilityService,  tmpDurabilityService);
#endif  // OMG_DDS_PERSISTENCE_SUPPORT
    ASSERT_EQ(nonDefaultDeadline,    tmpDeadline);
    ASSERT_EQ(nonDefaultBudget,      tmpBudget);
    ASSERT_EQ(nonDefaultLiveliness,  tmpLiveliness);
    ASSERT_EQ(nonDefaultReliability, tmpReliability);
    ASSERT_EQ(nonDefaultOrder,       tmpOrder);
    ASSERT_EQ(nonDefaultHistory,     tmpHistory);
    ASSERT_EQ(nonDefaultResources,   tmpResources);
    ASSERT_EQ(nonDefaultPriority,    tmpPriority);
    ASSERT_EQ(nonDefaultLifespan,    tmpLifespan);
    ASSERT_EQ(nonDefaultOwnership,   tmpOwnership);
    ASSERT_EQ(nonDefaultWdLifecycle, tmpWdLifecycle);
#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
    ASSERT_EQ(nonDefaultRepresentation, tmpRepresentation);
    ASSERT_EQ(nonDefaultTypeConsistencyEnforcement, tmpEnforcement);
#endif //  OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
    ASSERT_EQ(nonDefaultWriterBatching, tmpWriterBatching);
    ASSERT_EQ(nonDefaultPSMXInstances, tmpPSMXInstances);
    ASSERT_EQ(nonDefaultIgnoreLocal, tmpIgnoreLocal);

    ASSERT_EQ(nonDefaultUserData,    dwQosWConstructed.policy<UserData>());
    ASSERT_EQ(nonDefaultDurability,  dwQosWConstructed.policy<Durability>());
#ifdef  OMG_DDS_PERSISTENCE_SUPPORT
    ASSERT_EQ(nonDefaultDurabilityService,  dwQosWConstructed.policy<DurabilityService>());
#endif  // OMG_DDS_PERSISTENCE_SUPPORT
    ASSERT_EQ(nonDefaultDeadline,    dwQosWConstructed.policy<Deadline>());
    ASSERT_EQ(nonDefaultBudget,      dwQosWConstructed.policy<LatencyBudget>());
    ASSERT_EQ(nonDefaultLiveliness,  dwQosWConstructed.policy<Liveliness>());
    ASSERT_EQ(nonDefaultReliability, dwQosWConstructed.policy<Reliability>());
    ASSERT_EQ(nonDefaultOrder,       dwQosWConstructed.policy<DestinationOrder>());
    ASSERT_EQ(nonDefaultHistory,     dwQosWConstructed.policy<History>());
    ASSERT_EQ(nonDefaultResources,   dwQosWConstructed.policy<ResourceLimits>());
    ASSERT_EQ(nonDefaultPriority,    dwQosWConstructed.policy<TransportPriority>());
    ASSERT_EQ(nonDefaultLifespan,    dwQosWConstructed.policy<Lifespan>());
    ASSERT_EQ(nonDefaultOwnership,   dwQosWConstructed.policy<Ownership>());
    ASSERT_EQ(nonDefaultWdLifecycle, dwQosWConstructed.policy<WriterDataLifecycle>());
#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
    ASSERT_EQ(nonDefaultRepresentation, dwQosWConstructed.policy<DataRepresentation>());
    ASSERT_EQ(nonDefaultTypeConsistencyEnforcement, dwQosWConstructed.policy<TypeConsistencyEnforcement>());
#endif //  OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
    ASSERT_EQ(nonDefaultWriterBatching, dwQosWConstructed.policy<WriterBatching>());
    ASSERT_EQ(nonDefaultPSMXInstances, dwQosWConstructed.policy<PSMXInstances>());
    ASSERT_EQ(nonDefaultIgnoreLocal, dwQosWConstructed->policy<IgnoreLocal>());

#ifdef  OMG_DDS_OWNERSHIP_SUPPORT
    dwQosShifted >> tmpStrength;
    ASSERT_EQ(nonDefaultStrength,    tmpStrength);
    ASSERT_EQ(nonDefaultStrength,    dwQosWConstructed.policy<dds::core::policy::OwnershipStrength>());
#endif  // OMG_DDS_OWNERSHIP_SUPPORT
}

TEST(Qos, DataReader)
{
    DataReaderQos drQosDefault;

    TopicQos tQosShifted;
    tQosShifted << nonDefaultTopicData
                << nonDefaultDurability
#ifdef  OMG_DDS_PERSISTENCE_SUPPORT
                << nonDefaultDurabilityService
#endif  // OMG_DDS_PERSISTENCE_SUPPORT
                << nonDefaultDeadline
                << nonDefaultBudget
                << nonDefaultLiveliness
                << nonDefaultReliability
                << nonDefaultOrder
                << nonDefaultHistory
                << nonDefaultResources
                << nonDefaultPriority
                << nonDefaultLifespan
                << nonDefaultOwnership
#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
                << nonDefaultRepresentation
                << nonDefaultTypeConsistencyEnforcement
#endif //  OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
                ;

    /* Get non-default QoSses in different ways. */
    DataReaderQos drQosShifted;
    drQosShifted << nonDefaultUserData
                 << nonDefaultDurability
                 << nonDefaultDeadline
                 << nonDefaultBudget
                 << nonDefaultLiveliness
                 << nonDefaultReliability
                 << nonDefaultOrder
                 << nonDefaultHistory
                 << nonDefaultResources
                 << nonDefaultOwnership
                 << nonDefaultTbFilter
                 << nonDefaultRdLifecycle
#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
                 << nonDefaultRepresentation
                 << nonDefaultTypeConsistencyEnforcement
#endif //  OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
                 << nonDefaultPSMXInstances
                 << nonDefaultIgnoreLocal
                 ;
    DataReaderQos drQosRConstructed(drQosShifted);
    DataReaderQos drQosRAssigned1 = drQosShifted; /* Actually calls copy constructor. */
    DataReaderQos drQosRAssigned2;
    DataReaderQos drQosTConstructed(tQosShifted);
    DataReaderQos drQosTAssigned1 = tQosShifted; /* Actually calls copy constructor. */
    DataReaderQos drQosTAssigned2;
    drQosRAssigned2 = drQosShifted;
    drQosTAssigned2 = tQosShifted;

    /* Compare the QoSses. */
    ASSERT_NE(drQosDefault,      drQosRConstructed);
    ASSERT_NE(drQosDefault,      drQosRAssigned1);
    ASSERT_NE(drQosDefault,      drQosRAssigned2);
    ASSERT_NE(drQosDefault,      drQosTConstructed);
    ASSERT_NE(drQosDefault,      drQosTAssigned1);
    ASSERT_NE(drQosDefault,      drQosTAssigned2);
    ASSERT_NE(drQosRConstructed, drQosTConstructed);
    ASSERT_EQ(drQosRConstructed, drQosRAssigned2);
    ASSERT_EQ(drQosRAssigned1,   drQosRAssigned2);
    ASSERT_EQ(drQosTConstructed, drQosTAssigned2);
    ASSERT_EQ(drQosTAssigned1,   drQosTAssigned2);

    /* Compare the Policies (getting them in different ways). */
    drQosShifted >> tmpUserData;
    drQosShifted >> tmpDurability;
    drQosShifted >> tmpDeadline;
    drQosShifted >> tmpBudget;
    drQosShifted >> tmpLiveliness;
    drQosShifted >> tmpReliability;
    drQosShifted >> tmpOrder;
    drQosShifted >> tmpHistory;
    drQosShifted >> tmpResources;
    drQosShifted >> tmpOwnership;
    drQosShifted >> tmpTbFilter;
    drQosShifted >> tmpRdLifecycle;
#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
    drQosShifted >> tmpRepresentation;
    drQosShifted >> tmpEnforcement;
#endif //  OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
    drQosShifted >> tmpPSMXInstances;
    drQosShifted >> tmpIgnoreLocal;
    ASSERT_EQ(nonDefaultUserData,    tmpUserData);
    ASSERT_EQ(nonDefaultDurability,  tmpDurability);
    ASSERT_EQ(nonDefaultDeadline,    tmpDeadline);
    ASSERT_EQ(nonDefaultBudget,      tmpBudget);
    ASSERT_EQ(nonDefaultLiveliness,  tmpLiveliness);
    ASSERT_EQ(nonDefaultReliability, tmpReliability);
    ASSERT_EQ(nonDefaultOrder,       tmpOrder);
    ASSERT_EQ(nonDefaultHistory,     tmpHistory);
    ASSERT_EQ(nonDefaultResources,   tmpResources);
    ASSERT_EQ(nonDefaultOwnership,   tmpOwnership);
    ASSERT_EQ(nonDefaultTbFilter,    tmpTbFilter);
    ASSERT_EQ(nonDefaultRdLifecycle, tmpRdLifecycle);
#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
    ASSERT_EQ(nonDefaultRepresentation, tmpRepresentation);
    ASSERT_EQ(nonDefaultTypeConsistencyEnforcement, tmpEnforcement);
#endif //  OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
    ASSERT_EQ(nonDefaultPSMXInstances, tmpPSMXInstances);
    ASSERT_EQ(nonDefaultIgnoreLocal, tmpIgnoreLocal);

    ASSERT_EQ(nonDefaultUserData,    drQosRConstructed.policy<UserData>());
    ASSERT_EQ(nonDefaultDurability,  drQosRConstructed.policy<Durability>());
    ASSERT_EQ(nonDefaultDeadline,    drQosRConstructed.policy<Deadline>());
    ASSERT_EQ(nonDefaultBudget,      drQosRConstructed.policy<LatencyBudget>());
    ASSERT_EQ(nonDefaultLiveliness,  drQosRConstructed.policy<Liveliness>());
    ASSERT_EQ(nonDefaultReliability, drQosRConstructed.policy<Reliability>());
    ASSERT_EQ(nonDefaultOrder,       drQosRConstructed.policy<DestinationOrder>());
    ASSERT_EQ(nonDefaultHistory,     drQosRConstructed.policy<History>());
    ASSERT_EQ(nonDefaultResources,   drQosRConstructed.policy<ResourceLimits>());
    ASSERT_EQ(nonDefaultOwnership,   drQosRConstructed.policy<Ownership>());
    ASSERT_EQ(nonDefaultTbFilter,    drQosRConstructed.policy<TimeBasedFilter>());
    ASSERT_EQ(nonDefaultRdLifecycle, drQosRConstructed.policy<ReaderDataLifecycle>());
#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
    ASSERT_EQ(nonDefaultRepresentation, drQosRConstructed.policy<DataRepresentation>());
    ASSERT_EQ(nonDefaultTypeConsistencyEnforcement, drQosRConstructed.policy<TypeConsistencyEnforcement>());
#endif //  OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
    ASSERT_EQ(nonDefaultPSMXInstances, drQosRConstructed.policy<PSMXInstances>());
    ASSERT_EQ(nonDefaultIgnoreLocal, drQosRConstructed.policy<IgnoreLocal>());
}

TEST(Qos, invalid_values)
{
    History        invalidHistory;
    ResourceLimits invalidResources;
    PSMXInstances  invalidPSMXInstances;

    ASSERT_THROW({
        invalidHistory = History(dds::core::policy::HistoryKind::KEEP_LAST,
                                 0 /* depth */);
    }, dds::core::InconsistentPolicyError);

    ASSERT_THROW({
        invalidResources = ResourceLimits(0, /* max_samples */
                                          0,  /* max_instances */
                                          0   /* max_samples_per_instance */);
    }, dds::core::InvalidArgumentError);

    std::vector<std::string> instances;
    for (size_t i = 0; i <= DDS_MAX_PSMX_INSTANCES; i++)
      instances.push_back("instance_" + std::to_string(i));

    ASSERT_THROW({
        invalidPSMXInstances = PSMXInstances(instances);
    }, dds::core::InvalidArgumentError);
}

TEST(Qos, invalid_policies)
{
    TopicQos             tQos;
    DataWriterQos        dwQos;
    DataReaderQos        drQos;

    History        invalidHistory;
    invalidHistory.kind(dds::core::policy::HistoryKind::KEEP_LAST);
    invalidHistory.depth(0);

    ASSERT_THROW({
        tQos << invalidHistory;
    }, dds::core::InconsistentPolicyError);

    ASSERT_THROW({
        dwQos << invalidHistory;
    }, dds::core::InconsistentPolicyError);

    ASSERT_THROW({
        drQos << invalidHistory;
    }, dds::core::InconsistentPolicyError);

    ResourceLimits invalidResources;
    invalidResources.max_samples(0);
    invalidResources.max_instances(0);
    invalidResources.max_samples_per_instance(0);

    ASSERT_THROW({
        tQos << invalidResources;
    }, dds::core::InvalidArgumentError);

    ASSERT_THROW({
        dwQos << invalidResources;
    }, dds::core::InvalidArgumentError);

    ASSERT_THROW({
        drQos << invalidResources;
    }, dds::core::InvalidArgumentError);
}

TEST(Qos, policy_name)
{
    ASSERT_EQ(dds::core::policy::policy_name<UserData>::name(),            "UserData");
    ASSERT_EQ(dds::core::policy::policy_name<Property>::name(),            "Property");
    ASSERT_EQ(dds::core::policy::policy_name<BinaryProperty>::name(),      "BinaryProperty");
    ASSERT_EQ(dds::core::policy::policy_name<EntityName>::name(),          "EntityName");
    ASSERT_EQ(dds::core::policy::policy_name<Durability>::name(),          "Durability");
    ASSERT_EQ(dds::core::policy::policy_name<Presentation>::name(),        "Presentation");
    ASSERT_EQ(dds::core::policy::policy_name<Deadline>::name(),            "Deadline");
    ASSERT_EQ(dds::core::policy::policy_name<LatencyBudget>::name(),       "LatencyBudget");
    ASSERT_EQ(dds::core::policy::policy_name<TimeBasedFilter>::name(),     "TimeBasedFilter");
    ASSERT_EQ(dds::core::policy::policy_name<Ownership>::name(),           "Ownership");
#ifdef  OMG_DDS_OWNERSHIP_SUPPORT
    ASSERT_EQ(dds::core::policy::policy_name<OwnershipStrength>::name(),   "OwnershipStrength");
#endif  // OMG_DDS_OWNERSHIP_SUPPORT
    ASSERT_EQ(dds::core::policy::policy_name<Liveliness>::name(),          "Liveliness");
    ASSERT_EQ(dds::core::policy::policy_name<Partition>::name(),           "Partition");
    ASSERT_EQ(dds::core::policy::policy_name<Reliability>::name(),         "Reliability");
    ASSERT_EQ(dds::core::policy::policy_name<DestinationOrder>::name(),    "DestinationOrder");
    ASSERT_EQ(dds::core::policy::policy_name<History>::name(),             "History");
    ASSERT_EQ(dds::core::policy::policy_name<ResourceLimits>::name(),      "ResourceLimits");
    ASSERT_EQ(dds::core::policy::policy_name<EntityFactory>::name(),       "EntityFactory");
    ASSERT_EQ(dds::core::policy::policy_name<WriterDataLifecycle>::name(), "WriterDataLifecycle");
    ASSERT_EQ(dds::core::policy::policy_name<ReaderDataLifecycle>::name(), "ReaderDataLifecycle");
    ASSERT_EQ(dds::core::policy::policy_name<TopicData>::name(),           "TopicData");
    ASSERT_EQ(dds::core::policy::policy_name<GroupData>::name(),           "GroupData");
    ASSERT_EQ(dds::core::policy::policy_name<TransportPriority>::name(),   "TransportPriority");
    ASSERT_EQ(dds::core::policy::policy_name<Lifespan>::name(),            "Lifespan");
#ifdef  OMG_DDS_PERSISTENCE_SUPPORT
    ASSERT_EQ(dds::core::policy::policy_name<DurabilityService>::name(),   "DurabilityService");
#endif  // OMG_DDS_PERSISTENCE_SUPPORT
#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
    ASSERT_EQ(dds::core::policy::policy_name<DataRepresentation>::name(),  "DataRepresentation");
    ASSERT_EQ(dds::core::policy::policy_name<TypeConsistencyEnforcement>::name(),  "TypeConsistencyEnforcement");
#endif //  OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
    ASSERT_EQ(dds::core::policy::policy_name<WriterBatching>::name(),      "WriterBatching");
    ASSERT_EQ(dds::core::policy::policy_name<PSMXInstances>::name(),       "PSMXInstances");
    ASSERT_EQ(dds::core::policy::policy_name<IgnoreLocal>::name(),         "IgnoreLocal");
}

template <typename T>
static std::string print(const T& value)
{
    std::ostringstream os;
    os << value;
    return os.str();
}

TEST(QosPrint, policies)
{
    using dds::core::Duration;
    using dds::core::LENGTH_UNLIMITED;
    const dds::core::ByteSeq bytes = {0x00, 0x1f, 0xa0};

    EXPECT_EQ(print(UserData(bytes)), "UserData{value: [0x00, 0x1f, 0xa0]}");
    EXPECT_EQ(print(UserData()), "UserData{value: []}");
    EXPECT_EQ(print(TopicData(bytes)), "TopicData{value: [0x00, 0x1f, 0xa0]}");
    EXPECT_EQ(print(GroupData(bytes)), "GroupData{value: [0x00, 0x1f, 0xa0]}");
    EXPECT_EQ(print(EntityFactory(false)), "EntityFactory{autoenable_created_entities: false}");
    EXPECT_EQ(print(EntityName("a \"b\" \\")), "EntityName{name: \"a \\\"b\\\" \\\\\"}");
    EXPECT_EQ(print(TransportPriority(3)), "TransportPriority{value: 3}");
    EXPECT_EQ(print(Lifespan(Duration(1, 5))), "Lifespan{duration: 1.000000005s}");
    EXPECT_EQ(print(Deadline(Duration::infinite())), "Deadline{period: INFINITE}");
    EXPECT_EQ(print(LatencyBudget(Duration(0, 0))), "LatencyBudget{duration: 0.000000000s}");
    EXPECT_EQ(print(TimeBasedFilter(Duration(2, 0))), "TimeBasedFilter{minimum_separation: 2.000000000s}");
    EXPECT_EQ(print(Partition(dds::core::StringSeq{"a", "b"})), "Partition{name: [\"a\", \"b\"]}");
    EXPECT_EQ(print(Ownership(OwnershipKind::SHARED)), "Ownership{kind: SHARED}");
#ifdef  OMG_DDS_OWNERSHIP_SUPPORT
    EXPECT_EQ(print(OwnershipStrength(7)), "OwnershipStrength{value: 7}");
#endif  // OMG_DDS_OWNERSHIP_SUPPORT
    EXPECT_EQ(print(WriterDataLifecycle(true)), "WriterDataLifecycle{autodispose_unregistered_instances: true}");
    EXPECT_EQ(print(WriterBatching(true)), "WriterBatching{batch_updates: true}");
    EXPECT_EQ(print(ReaderDataLifecycle(Duration(1, 0), Duration::infinite())),
              "ReaderDataLifecycle{autopurge_nowriter_samples_delay: 1.000000000s, autopurge_disposed_samples_delay: INFINITE}");
    EXPECT_EQ(print(Durability(DurabilityKind::TRANSIENT_LOCAL)), "Durability{kind: TRANSIENT_LOCAL}");
    EXPECT_EQ(print(Presentation(PresentationAccessScopeKind::TOPIC, true, false)),
              "Presentation{access_scope: TOPIC, coherent_access: true, ordered_access: false}");
    EXPECT_EQ(print(Reliability(ReliabilityKind::RELIABLE, Duration(0, 100000000))),
              "Reliability{kind: RELIABLE, max_blocking_time: 0.100000000s}");
    EXPECT_EQ(print(DestinationOrder(DestinationOrderKind::BY_SOURCE_TIMESTAMP)), "DestinationOrder{kind: BY_SOURCE_TIMESTAMP}");
    EXPECT_EQ(print(History(HistoryKind::KEEP_LAST, 4)), "History{kind: KEEP_LAST, depth: 4}");
    EXPECT_EQ(print(ResourceLimits(8, LENGTH_UNLIMITED, 2)),
              "ResourceLimits{max_samples: 8, max_instances: LENGTH_UNLIMITED, max_samples_per_instance: 2}");
    EXPECT_EQ(print(Liveliness(LivelinessKind::MANUAL_BY_TOPIC, Duration(3, 0))),
              "Liveliness{kind: MANUAL_BY_TOPIC, lease_duration: 3.000000000s}");
#ifdef  OMG_DDS_PERSISTENCE_SUPPORT
    EXPECT_EQ(print(DurabilityService(Duration(1, 0), HistoryKind::KEEP_ALL, 1, 2, 3, LENGTH_UNLIMITED)),
              "DurabilityService{service_cleanup_delay: 1.000000000s, history_kind: KEEP_ALL, history_depth: 1, "
              "max_samples: 2, max_instances: 3, max_samples_per_instance: LENGTH_UNLIMITED}");
#endif  // OMG_DDS_PERSISTENCE_SUPPORT
#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
    EXPECT_EQ(print(DataRepresentation(DataRepresentationIdSeq{DataRepresentationId::XCDR1, DataRepresentationId::XCDR2})),
              "DataRepresentation{value: [XCDR1, XCDR2]}");
    EXPECT_EQ(print(TypeConsistencyEnforcement(TypeConsistencyKind::ALLOW_TYPE_COERCION, true, false, true, false, true)),
              "TypeConsistencyEnforcement{kind: ALLOW_TYPE_COERCION, ignore_sequence_bounds: true, ignore_string_bounds: false, "
              "ignore_member_names: true, prevent_type_widening: false, force_type_validation: true}");
#endif //  OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
    EXPECT_EQ(print(PSMXInstances(dds::core::StringSeq{"cdds"})), "PSMXInstances{instances: [\"cdds\"]}");
    EXPECT_EQ(print(IgnoreLocal(IgnoreLocalKind::PROCESS)), "IgnoreLocal{kind: PROCESS}");
}

TEST(QosPrint, properties_hide_secrets)
{
    Property property;
    property.set(Property::Entry("dds.sec.auth.private_key", "data:,secret"));
    property.set(Property::Entry("dds.sec.auth.password", "secret"));
    property.set(Property::Entry("key", "value"));

    EXPECT_EQ(print(property),
              "Property{\"dds.sec.auth.password\": <hidden>, \"dds.sec.auth.private_key\": <hidden>, \"key\": \"value\"}");
}

TEST(QosPrint, properties_hide_secrets_with_embedded_nul)
{
    /* The C API reads this name as "dds.sec.auth.password". */
    const std::string name = std::string("dds.sec.auth.password") + '\0' + "x";
    Property property;
    property.set(Property::Entry(name, "secret"));

    EXPECT_EQ(print(property), "Property{\"dds.sec.auth.password\\x00x\": <hidden>}");
}

TEST(QosPrint, strings_escape_control_characters)
{
    EXPECT_EQ(print(EntityName("a\nb\rc\td")), "EntityName{name: \"a\\nb\\rc\\td\"}");
    EXPECT_EQ(print(EntityName("\x1b[31m\x7f")), "EntityName{name: \"\\x1b[31m\\x7f\"}");
    EXPECT_EQ(print(EntityName("\"\\")), "EntityName{name: \"\\\"\\\\\"}");
    /* U+0080, U+0085, U+009B, U+009F, U+2028 and U+2029 */
    EXPECT_EQ(print(EntityName("\xc2\x80\xc2\x85\xc2\x9b\xc2\x9f")), "EntityName{name: \"\\u0080\\u0085\\u009b\\u009f\"}");
    EXPECT_EQ(print(EntityName("a\xe2\x80\xa8" "b\xe2\x80\xa9" "c")), "EntityName{name: \"a\\u2028b\\u2029c\"}");
}

TEST(QosPrint, strings_keep_other_utf8)
{
    /* The characters next to the escaped ones (U+00A0, U+2027, U+202A), text
     * of two to four bytes per character, and incomplete sequences. */
    for (const std::string str : {"\xc2\xa0", "\xe2\x80\xa7", "\xe2\x80\xaa",
                                  "M\xc3\xbcller", "\xe6\x97\xa5\xe6\x9c\xac", "\xf0\x9f\x98\x80",
                                  "\xc2", "\xe2", "\xe2\x80"}) {
        EXPECT_EQ(print(EntityName(str)), "EntityName{name: \"" + str + "\"}");
    }
}

TEST(QosPrint, entity_qos)
{
    PublisherQos pub;
    pub << Partition("p");
    const std::string str = print(pub);
    EXPECT_EQ(str.find("PublisherQos{Presentation{access_scope: INSTANCE, coherent_access: false, ordered_access: false}, "
                       "Partition{name: [\"p\"]}, GroupData{value: []}, EntityFactory{autoenable_created_entities: true}, present: 0x"), 0u) << str;

    EXPECT_EQ(print(DomainParticipantQos()).find("DomainParticipantQos{UserData{"), 0u);
    EXPECT_EQ(print(TopicQos()).find("TopicQos{TopicData{"), 0u);
    EXPECT_EQ(print(SubscriberQos()).find("SubscriberQos{Presentation{"), 0u);
    EXPECT_EQ(print(DataReaderQos()).find("DataReaderQos{UserData{"), 0u);
    EXPECT_EQ(print(DataWriterQos()).find("DataWriterQos{UserData{"), 0u);

    EXPECT_EQ(::testing::PrintToString(pub), str);
}

TEST(QosPrint, independent_of_stream_format)
{
    const History history(HistoryKind::KEEP_LAST, 20);
    std::ostringstream os;
    os << std::hex << std::showbase << history << " " << 16;
    EXPECT_EQ(os.str(), "History{kind: KEEP_LAST, depth: 20} 0x10");
}

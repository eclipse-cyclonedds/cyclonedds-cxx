// Copyright(c) 2006 to 2020 ZettaScale Technology and others
//
// This program and the accompanying materials are made available under the
// terms of the Eclipse Public License v. 2.0 which is available at
// http://www.eclipse.org/legal/epl-2.0, or the Eclipse Distribution License
// v. 1.0 which is available at
// http://www.eclipse.org/org/documents/edl-v10.php.
//
// SPDX-License-Identifier: EPL-2.0 OR BSD-3-Clause
 
/**
 * @file
 */

#ifndef CYCLONEDDS_DOMAIN_QOS_DOMAIN_PARTICIPANT_QOS_DELEGATE_HPP_
#define CYCLONEDDS_DOMAIN_QOS_DOMAIN_PARTICIPANT_QOS_DELEGATE_HPP_

#include <dds/core/policy/CorePolicy.hpp>

#include <ostream>

struct _DDS_NamedDomainParticipantQos;

namespace org
{
namespace eclipse
{
namespace cyclonedds
{
namespace domain
{
namespace qos
{

class OMG_DDS_API DomainParticipantQosDelegate
{
public:
    DomainParticipantQosDelegate();

    void policy(const dds::core::policy::UserData& ud);
    void policy(const dds::core::policy::Property& prop);
    void policy(const dds::core::policy::BinaryProperty& prop);
    void policy(const dds::core::policy::EntityName& entity_name);
    void policy(const dds::core::policy::EntityFactory& efp);

    template <typename POLICY> const POLICY& policy() const;
    template <typename POLICY> POLICY& policy();

    /* The returned ddsc QoS has to be freed. */
    dds_qos_t* ddsc_qos() const;
    void ddsc_qos(const dds_qos_t* qos, bool copy_flags);

    void named_qos(const struct _DDS_NamedDomainParticipantQos &qos);

    void check() const;

    bool operator ==(const DomainParticipantQosDelegate& other) const;

    const uint64_t &present() const {return present_;}
    uint64_t &present() {return present_;}
private:
    uint64_t                          present_ = 0;
    dds::core::policy::UserData       user_data_;
    dds::core::policy::Property       prop_;
    dds::core::policy::BinaryProperty bin_prop_;
    dds::core::policy::EntityName     entity_name_;
    dds::core::policy::EntityFactory  entity_factory_;
};

// Human readable output for logging and debugging, the format may change
OMG_DDS_API std::ostream& operator <<(std::ostream& os, const DomainParticipantQosDelegate& qos);



//==============================================================================


template<>
inline const dds::core::policy::UserData&
DomainParticipantQosDelegate::policy<dds::core::policy::UserData> () const
{
    return user_data_;
}

template<>
OMG_DDS_API dds::core::policy::UserData&
DomainParticipantQosDelegate::policy<dds::core::policy::UserData> ();

template<>
inline const dds::core::policy::Property&
DomainParticipantQosDelegate::policy<dds::core::policy::Property> () const
{
    return prop_;
}

template<>
OMG_DDS_API dds::core::policy::Property&
DomainParticipantQosDelegate::policy<dds::core::policy::Property> ();

template<>
inline const dds::core::policy::BinaryProperty&
DomainParticipantQosDelegate::policy<dds::core::policy::BinaryProperty> () const
{
    return bin_prop_;
}

template<>
OMG_DDS_API dds::core::policy::BinaryProperty&
DomainParticipantQosDelegate::policy<dds::core::policy::BinaryProperty> ();

template<>
inline const dds::core::policy::EntityName&
DomainParticipantQosDelegate::policy<dds::core::policy::EntityName> () const
{
    return entity_name_;
}

template<>
OMG_DDS_API dds::core::policy::EntityName&
DomainParticipantQosDelegate::policy<dds::core::policy::EntityName> ();


template<>
inline const dds::core::policy::EntityFactory&
DomainParticipantQosDelegate::policy<dds::core::policy::EntityFactory> () const
{
    return entity_factory_;
}

template<>
OMG_DDS_API dds::core::policy::EntityFactory&
DomainParticipantQosDelegate::policy<dds::core::policy::EntityFactory> ();

}
}
}
}
}

#endif /* CYCLONEDDS_DOMAIN_QOS_DOMAIN_PARTICIPANT_QOS_DELEGATE_HPP_ */

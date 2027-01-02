// Copyright(c) 2027 ZettaScale Technology and others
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
 * Human readable output of the QoS policies and the QoS of all entities.
 */

#include <iomanip>
#include <locale>
#include <sstream>
#include <string>

#include <dds/core/policy/CorePolicy.hpp>
#include <org/eclipse/cyclonedds/domain/qos/DomainParticipantQosDelegate.hpp>
#include <org/eclipse/cyclonedds/pub/qos/DataWriterQosDelegate.hpp>
#include <org/eclipse/cyclonedds/pub/qos/PublisherQosDelegate.hpp>
#include <org/eclipse/cyclonedds/sub/qos/DataReaderQosDelegate.hpp>
#include <org/eclipse/cyclonedds/sub/qos/SubscriberQosDelegate.hpp>
#include <org/eclipse/cyclonedds/topic/qos/TopicQosDelegate.hpp>

namespace
{

using namespace dds::core::policy;

/* No default in these, so the compiler warns about missing enumerators. */
const char* name_of(DestinationOrderKind::Type kind)
{
    switch (kind)
    {
    case DestinationOrderKind::BY_RECEPTION_TIMESTAMP: return "BY_RECEPTION_TIMESTAMP";
    case DestinationOrderKind::BY_SOURCE_TIMESTAMP: return "BY_SOURCE_TIMESTAMP";
    }
    return nullptr;
}

const char* name_of(DurabilityKind::Type kind)
{
    switch (kind)
    {
    case DurabilityKind::VOLATILE: return "VOLATILE";
    case DurabilityKind::TRANSIENT_LOCAL: return "TRANSIENT_LOCAL";
#ifdef OMG_DDS_PERSISTENCE_SUPPORT
    case DurabilityKind::TRANSIENT: return "TRANSIENT";
    case DurabilityKind::PERSISTENT: return "PERSISTENT";
#endif  // OMG_DDS_PERSISTENCE_SUPPORT
    }
    return nullptr;
}

const char* name_of(HistoryKind::Type kind)
{
    switch (kind)
    {
    case HistoryKind::KEEP_LAST: return "KEEP_LAST";
    case HistoryKind::KEEP_ALL: return "KEEP_ALL";
    }
    return nullptr;
}

const char* name_of(LivelinessKind::Type kind)
{
    switch (kind)
    {
    case LivelinessKind::AUTOMATIC: return "AUTOMATIC";
    case LivelinessKind::MANUAL_BY_PARTICIPANT: return "MANUAL_BY_PARTICIPANT";
    case LivelinessKind::MANUAL_BY_TOPIC: return "MANUAL_BY_TOPIC";
    }
    return nullptr;
}

const char* name_of(OwnershipKind::Type kind)
{
    switch (kind)
    {
    case OwnershipKind::SHARED: return "SHARED";
#ifdef OMG_DDS_OWNERSHIP_SUPPORT
    case OwnershipKind::EXCLUSIVE: return "EXCLUSIVE";
#endif  // OMG_DDS_OWNERSHIP_SUPPORT
    }
    return nullptr;
}

const char* name_of(PresentationAccessScopeKind::Type kind)
{
    switch (kind)
    {
    case PresentationAccessScopeKind::INSTANCE: return "INSTANCE";
    case PresentationAccessScopeKind::TOPIC: return "TOPIC";
#ifdef OMG_DDS_OBJECT_MODEL_SUPPORT
    case PresentationAccessScopeKind::GROUP: return "GROUP";
#endif  // OMG_DDS_OBJECT_MODEL_SUPPORT
    }
    return nullptr;
}

const char* name_of(ReliabilityKind::Type kind)
{
    switch (kind)
    {
    case ReliabilityKind::BEST_EFFORT: return "BEST_EFFORT";
    case ReliabilityKind::RELIABLE: return "RELIABLE";
    }
    return nullptr;
}

const char* name_of(IgnoreLocalKind::Type kind)
{
    switch (kind)
    {
    case IgnoreLocalKind::NONE: return "NONE";
    case IgnoreLocalKind::PARTICIPANT: return "PARTICIPANT";
    case IgnoreLocalKind::PROCESS: return "PROCESS";
    }
    return nullptr;
}

const char* name_of(DataRepresentationId::Type kind)
{
    switch (kind)
    {
    case DataRepresentationId::XCDR1: return "XCDR1";
    case DataRepresentationId::XML: return "XML";
    case DataRepresentationId::XCDR2: return "XCDR2";
    }
    return nullptr;
}

const char* name_of(TypeConsistencyKind::Type kind)
{
    switch (kind)
    {
    case TypeConsistencyKind::DISALLOW_TYPE_COERCION: return "DISALLOW_TYPE_COERCION";
    case TypeConsistencyKind::ALLOW_TYPE_COERCION: return "ALLOW_TYPE_COERCION";
    }
    return nullptr;
}

/**
 * Formats as "Name{field: value, ...}". It uses a stream of its own, so the
 * format flags and the locale of the destination don't influence the values.
 */
class Printer
{
public:
    explicit Printer(const char* name)
    {
        os_.imbue(std::locale::classic());
        os_ << std::boolalpha << name << "{";
    }

    template <typename T>
    Printer& item(const T& value)
    {
        separate();
        os_ << value;
        return *this;
    }

    template <typename T>
    Printer& field(const char* name, const T& value)
    {
        label(name);
        os_ << value;
        return *this;
    }

    template <typename T>
    Printer& kind(const char* name, T value)
    {
        label(name);
        write_kind(value);
        return *this;
    }

    template <typename T>
    Printer& kinds(const char* name, const T& values)
    {
        label(name);
        write_list(values, [this](const typename T::value_type& v) { write_kind(v.underlying()); });
        return *this;
    }

    Printer& limit(const char* name, int32_t value)
    {
        label(name);
        if (value == dds::core::LENGTH_UNLIMITED) {
            os_ << "LENGTH_UNLIMITED";
        } else {
            os_ << value;
        }
        return *this;
    }

    Printer& duration(const char* name, const dds::core::Duration& value)
    {
        label(name);
        if (value == dds::core::Duration::infinite()) {
            os_ << "INFINITE";
        } else {
            os_ << value.sec() << "." << std::setw(9) << std::setfill('0') << value.nanosec() << "s";
        }
        return *this;
    }

    Printer& string(const char* name, const std::string& value)
    {
        label(name);
        write(value);
        return *this;
    }

    Printer& strings(const char* name, const dds::core::StringSeq& values)
    {
        label(name);
        write_list(values, [this](const std::string& v) { write(v); });
        return *this;
    }

    Printer& bytes(const char* name, const dds::core::ByteSeq& value)
    {
        label(name);
        write(value);
        return *this;
    }

    template <typename T>
    Printer& properties(const T& values)
    {
        for (const auto& property : values) {
            separate();
            write(property.first);
            os_ << ": ";
            if (is_secret(property.first)) {
                os_ << "<hidden>";
            } else {
                write(property.second);
            }
        }
        return *this;
    }

    /* QoS with the same values differ if not the same policies are set. */
    Printer& present(uint64_t mask)
    {
        label("present");
        os_ << "0x" << std::hex << mask << std::dec;
        return *this;
    }

    std::string str() const
    {
        return os_.str() + "}";
    }

private:
    void separate()
    {
        if (!first_) {
            os_ << ", ";
        }
        first_ = false;
    }

    void label(const char* name)
    {
        separate();
        os_ << name << ": ";
    }

    template <typename T>
    void write_kind(T value)
    {
        const char* name = name_of(value);
        if (name) {
            os_ << name;
        } else {
            os_ << static_cast<int>(value);
        }
    }

    template <typename T, typename F>
    void write_list(const T& values, F write_value)
    {
        const char* separator = "";
        os_ << "[";
        for (const auto& value : values) {
            os_ << separator;
            write_value(value);
            separator = ", ";
        }
        os_ << "]";
    }

    /* Control characters and Unicode line separators are escaped: a string can
     * come from another participant and must not be able to break up or fake
     * log lines. */
    void write(const std::string& value)
    {
        os_ << '"';
        for (size_t i = 0; i < value.size(); ++i) {
            const uint8_t byte = static_cast<uint8_t>(value[i]);
            if (byte == '"' || byte == '\\') {
                os_ << '\\' << value[i];
            } else if (byte == '\n') {
                os_ << "\\n";
            } else if (byte == '\r') {
                os_ << "\\r";
            } else if (byte == '\t') {
                os_ << "\\t";
            } else if (byte < 0x20 || byte == 0x7f) {
                os_ << "\\x";
                write_hex(byte);
            } else if (byte == 0xc2 && is_between(value, i + 1, 0x80, 0x9f)) {
                /* U+0080 - U+009F: control characters */
                os_ << "\\u00";
                write_hex(static_cast<uint8_t>(value[i + 1]));
                i += 1;
            } else if (byte == 0xe2 && is_between(value, i + 1, 0x80, 0x80) && is_between(value, i + 2, 0xa8, 0xa9)) {
                /* U+2028, U+2029: line and paragraph separator */
                os_ << (static_cast<uint8_t>(value[i + 2]) == 0xa8 ? "\\u2028" : "\\u2029");
                i += 2;
            } else {
                os_ << value[i];
            }
        }
        os_ << '"';
    }

    static bool is_between(const std::string& value, size_t index, uint8_t first, uint8_t last)
    {
        return index < value.size() &&
               static_cast<uint8_t>(value[index]) >= first &&
               static_cast<uint8_t>(value[index]) <= last;
    }

    void write(const dds::core::ByteSeq& value)
    {
        write_list(value, [this](uint8_t v) { os_ << "0x"; write_hex(v); });
    }

    void write_hex(uint8_t value)
    {
        static const char digits[] = "0123456789abcdef";
        os_ << digits[value >> 4] << digits[value & 0xf];
    }

    /* The values of these must not end up in a log. The C API only sees the
     * name up to the first NUL, so that is what has to be compared. */
    static bool is_secret(const std::string& property)
    {
        const std::string name(property.c_str());
        return name == "dds.sec.auth.private_key" ||
               name == "dds.sec.auth.password";
    }

    std::ostringstream os_;
    bool first_ = true;
};

}

namespace org { namespace eclipse { namespace cyclonedds { namespace core { namespace policy {

std::ostream& operator <<(std::ostream& os, const DeadlineDelegate& policy)
{
    return os << Printer("Deadline")
        .duration("period", policy.period())
        .str();
}

std::ostream& operator <<(std::ostream& os, const DestinationOrderDelegate& policy)
{
    return os << Printer("DestinationOrder")
        .kind("kind", policy.kind())
        .str();
}

std::ostream& operator <<(std::ostream& os, const DurabilityDelegate& policy)
{
    return os << Printer("Durability")
        .kind("kind", policy.kind())
        .str();
}

#ifdef OMG_DDS_PERSISTENCE_SUPPORT
std::ostream& operator <<(std::ostream& os, const DurabilityServiceDelegate& policy)
{
    return os << Printer("DurabilityService")
        .duration("service_cleanup_delay", policy.service_cleanup_delay())
        .kind("history_kind", policy.history_kind())
        .field("history_depth", policy.history_depth())
        .limit("max_samples", policy.max_samples())
        .limit("max_instances", policy.max_instances())
        .limit("max_samples_per_instance", policy.max_samples_per_instance())
        .str();
}
#endif  // OMG_DDS_PERSISTENCE_SUPPORT

std::ostream& operator <<(std::ostream& os, const EntityFactoryDelegate& policy)
{
    return os << Printer("EntityFactory")
        .field("autoenable_created_entities", policy.auto_enable())
        .str();
}

std::ostream& operator <<(std::ostream& os, const GroupDataDelegate& policy)
{
    return os << Printer("GroupData")
        .bytes("value", policy.value())
        .str();
}

std::ostream& operator <<(std::ostream& os, const TopicDataDelegate& policy)
{
    return os << Printer("TopicData")
        .bytes("value", policy.value())
        .str();
}

std::ostream& operator <<(std::ostream& os, const UserDataDelegate& policy)
{
    return os << Printer("UserData")
        .bytes("value", policy.value())
        .str();
}

std::ostream& operator <<(std::ostream& os, const HistoryDelegate& policy)
{
    return os << Printer("History")
        .kind("kind", policy.kind())
        .field("depth", policy.depth())
        .str();
}

std::ostream& operator <<(std::ostream& os, const LatencyBudgetDelegate& policy)
{
    return os << Printer("LatencyBudget")
        .duration("duration", policy.duration())
        .str();
}

std::ostream& operator <<(std::ostream& os, const LifespanDelegate& policy)
{
    return os << Printer("Lifespan")
        .duration("duration", policy.duration())
        .str();
}

std::ostream& operator <<(std::ostream& os, const LivelinessDelegate& policy)
{
    return os << Printer("Liveliness")
        .kind("kind", policy.kind())
        .duration("lease_duration", policy.lease_duration())
        .str();
}

std::ostream& operator <<(std::ostream& os, const OwnershipDelegate& policy)
{
    return os << Printer("Ownership")
        .kind("kind", policy.kind())
        .str();
}

#ifdef OMG_DDS_OWNERSHIP_SUPPORT
std::ostream& operator <<(std::ostream& os, const OwnershipStrengthDelegate& policy)
{
    return os << Printer("OwnershipStrength")
        .field("value", policy.strength())
        .str();
}
#endif  // OMG_DDS_OWNERSHIP_SUPPORT

std::ostream& operator <<(std::ostream& os, const PartitionDelegate& policy)
{
    return os << Printer("Partition")
        .strings("name", policy.name())
        .str();
}

std::ostream& operator <<(std::ostream& os, const PresentationDelegate& policy)
{
    return os << Printer("Presentation")
        .kind("access_scope", policy.access_scope())
        .field("coherent_access", policy.coherent_access())
        .field("ordered_access", policy.ordered_access())
        .str();
}

std::ostream& operator <<(std::ostream& os, const ReaderDataLifecycleDelegate& policy)
{
    return os << Printer("ReaderDataLifecycle")
        .duration("autopurge_nowriter_samples_delay", policy.autopurge_nowriter_samples_delay())
        .duration("autopurge_disposed_samples_delay", policy.autopurge_disposed_samples_delay())
        .str();
}

std::ostream& operator <<(std::ostream& os, const ReliabilityDelegate& policy)
{
    return os << Printer("Reliability")
        .kind("kind", policy.kind())
        .duration("max_blocking_time", policy.max_blocking_time())
        .str();
}

std::ostream& operator <<(std::ostream& os, const ResourceLimitsDelegate& policy)
{
    return os << Printer("ResourceLimits")
        .limit("max_samples", policy.max_samples())
        .limit("max_instances", policy.max_instances())
        .limit("max_samples_per_instance", policy.max_samples_per_instance())
        .str();
}

std::ostream& operator <<(std::ostream& os, const TimeBasedFilterDelegate& policy)
{
    return os << Printer("TimeBasedFilter")
        .duration("minimum_separation", policy.min_separation())
        .str();
}

std::ostream& operator <<(std::ostream& os, const TransportPriorityDelegate& policy)
{
    return os << Printer("TransportPriority")
        .field("value", policy.value())
        .str();
}

std::ostream& operator <<(std::ostream& os, const PropertyDelegate& policy)
{
    return os << Printer("Property")
        .properties(policy.get_all())
        .str();
}

std::ostream& operator <<(std::ostream& os, const BinaryPropertyDelegate& policy)
{
    return os << Printer("BinaryProperty")
        .properties(policy.get_all())
        .str();
}

std::ostream& operator <<(std::ostream& os, const EntityNameDelegate& policy)
{
    return os << Printer("EntityName")
        .string("name", policy.name())
        .str();
}

std::ostream& operator <<(std::ostream& os, const WriterDataLifecycleDelegate& policy)
{
    return os << Printer("WriterDataLifecycle")
        .field("autodispose_unregistered_instances", policy.autodispose())
        .str();
}

std::ostream& operator <<(std::ostream& os, const WriterBatchingDelegate& policy)
{
    return os << Printer("WriterBatching")
        .field("batch_updates", policy.batch_updates())
        .str();
}

std::ostream& operator <<(std::ostream& os, const IgnoreLocalDelegate& policy)
{
    return os << Printer("IgnoreLocal")
        .kind("kind", policy.kind())
        .str();
}

std::ostream& operator <<(std::ostream& os, const PSMXInstancesDelegate& policy)
{
    return os << Printer("PSMXInstances")
        .strings("instances", policy.instances())
        .str();
}

#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
std::ostream& operator <<(std::ostream& os, const DataRepresentationDelegate& policy)
{
    return os << Printer("DataRepresentation")
        .kinds("value", policy.value())
        .str();
}
#endif  // OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT

#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
std::ostream& operator <<(std::ostream& os, const TypeConsistencyEnforcementDelegate& policy)
{
    return os << Printer("TypeConsistencyEnforcement")
        .kind("kind", policy.kind().underlying())
        .field("ignore_sequence_bounds", policy.ignore_sequence_bounds())
        .field("ignore_string_bounds", policy.ignore_string_bounds())
        .field("ignore_member_names", policy.ignore_member_names())
        .field("prevent_type_widening", policy.prevent_type_widening())
        .field("force_type_validation", policy.force_type_validation())
        .str();
}
#endif  // OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT

}}}}}

namespace org { namespace eclipse { namespace cyclonedds { namespace topic { namespace qos {

std::ostream& operator <<(std::ostream& os, const TopicQosDelegate& qos)
{
    using namespace dds::core::policy;

    return os << Printer("TopicQos")
        .item(qos.policy<TopicData>())
        .item(qos.policy<Durability>())
#ifdef  OMG_DDS_PERSISTENCE_SUPPORT
        .item(qos.policy<DurabilityService>())
#endif  // OMG_DDS_PERSISTENCE_SUPPORT
        .item(qos.policy<Deadline>())
        .item(qos.policy<LatencyBudget>())
        .item(qos.policy<Liveliness>())
        .item(qos.policy<Reliability>())
        .item(qos.policy<DestinationOrder>())
        .item(qos.policy<History>())
        .item(qos.policy<ResourceLimits>())
        .item(qos.policy<TransportPriority>())
        .item(qos.policy<Lifespan>())
        .item(qos.policy<Ownership>())
#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
        .item(qos.policy<DataRepresentation>())
        .item(qos.policy<TypeConsistencyEnforcement>())
#endif //  OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
        .present(qos.present())
        .str();
}

}}}}}

namespace org { namespace eclipse { namespace cyclonedds { namespace sub { namespace qos {

std::ostream& operator <<(std::ostream& os, const SubscriberQosDelegate& qos)
{
    using namespace dds::core::policy;

    return os << Printer("SubscriberQos")
        .item(qos.policy<Presentation>())
        .item(qos.policy<Partition>())
        .item(qos.policy<GroupData>())
        .item(qos.policy<EntityFactory>())
        .present(qos.present())
        .str();
}

}}}}}

namespace org { namespace eclipse { namespace cyclonedds { namespace sub { namespace qos {

std::ostream& operator <<(std::ostream& os, const DataReaderQosDelegate& qos)
{
    using namespace dds::core::policy;

    return os << Printer("DataReaderQos")
        .item(qos.policy<UserData>())
        .item(qos.policy<Property>())
        .item(qos.policy<BinaryProperty>())
        .item(qos.policy<EntityName>())
        .item(qos.policy<Durability>())
        .item(qos.policy<Deadline>())
        .item(qos.policy<LatencyBudget>())
        .item(qos.policy<Liveliness>())
        .item(qos.policy<Reliability>())
        .item(qos.policy<DestinationOrder>())
        .item(qos.policy<History>())
        .item(qos.policy<ResourceLimits>())
        .item(qos.policy<Ownership>())
        .item(qos.policy<TimeBasedFilter>())
        .item(qos.policy<ReaderDataLifecycle>())
#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
        .item(qos.policy<DataRepresentation>())
        .item(qos.policy<TypeConsistencyEnforcement>())
#endif //  OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
        .item(qos.policy<PSMXInstances>())
        .item(qos.policy<IgnoreLocal>())
        .present(qos.present())
        .str();
}

}}}}}

namespace org { namespace eclipse { namespace cyclonedds { namespace pub { namespace qos {

std::ostream& operator <<(std::ostream& os, const DataWriterQosDelegate& qos)
{
    using namespace dds::core::policy;

    return os << Printer("DataWriterQos")
        .item(qos.policy<UserData>())
        .item(qos.policy<Property>())
        .item(qos.policy<BinaryProperty>())
        .item(qos.policy<EntityName>())
        .item(qos.policy<Durability>())
#ifdef  OMG_DDS_PERSISTENCE_SUPPORT
        .item(qos.policy<DurabilityService>())
#endif  // OMG_DDS_PERSISTENCE_SUPPORT
        .item(qos.policy<Deadline>())
        .item(qos.policy<LatencyBudget>())
        .item(qos.policy<Liveliness>())
        .item(qos.policy<Reliability>())
        .item(qos.policy<DestinationOrder>())
        .item(qos.policy<History>())
        .item(qos.policy<ResourceLimits>())
        .item(qos.policy<TransportPriority>())
        .item(qos.policy<Lifespan>())
        .item(qos.policy<Ownership>())
#ifdef  OMG_DDS_OWNERSHIP_SUPPORT
        .item(qos.policy<OwnershipStrength>())
#endif  // OMG_DDS_OWNERSHIP_SUPPORT
        .item(qos.policy<WriterDataLifecycle>())
#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
        .item(qos.policy<DataRepresentation>())
        .item(qos.policy<TypeConsistencyEnforcement>())
#endif //  OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT
        .item(qos.policy<WriterBatching>())
        .item(qos.policy<PSMXInstances>())
        .item(qos.policy<IgnoreLocal>())
        .present(qos.present())
        .str();
}

}}}}}

namespace org { namespace eclipse { namespace cyclonedds { namespace pub { namespace qos {

std::ostream& operator <<(std::ostream& os, const PublisherQosDelegate& qos)
{
    using namespace dds::core::policy;

    return os << Printer("PublisherQos")
        .item(qos.policy<Presentation>())
        .item(qos.policy<Partition>())
        .item(qos.policy<GroupData>())
        .item(qos.policy<EntityFactory>())
        .present(qos.present())
        .str();
}

}}}}}

namespace org { namespace eclipse { namespace cyclonedds { namespace domain { namespace qos {

std::ostream& operator <<(std::ostream& os, const DomainParticipantQosDelegate& qos)
{
    using namespace dds::core::policy;

    return os << Printer("DomainParticipantQos")
        .item(qos.policy<UserData>())
        .item(qos.policy<Property>())
        .item(qos.policy<BinaryProperty>())
        .item(qos.policy<EntityName>())
        .item(qos.policy<EntityFactory>())
        .present(qos.present())
        .str();
}

}}}}}

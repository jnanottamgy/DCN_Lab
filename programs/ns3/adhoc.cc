/*
 * DCN Lab - Exercise 8B: Infrastructure-less (ad hoc) wireless network
 * Generate two traffic flows between nodes and analyse its performance.
 *
 * Base file : ns-3.xx/examples/wireless/wifi-simple-adhoc.cc
 *
 *      n0 (10.1.1.1)  ~ ~ ~ ~ ~ ~ ~ ~  n1 (10.1.1.2)     Flow 1 : n0 -> n1 (UDP)
 *                   (802.11b ad hoc, no AP)
 *      n2 (10.1.1.3)  ~ ~ ~ ~ ~ ~ ~ ~  n3 (10.1.1.4)     Flow 2 : n2 -> n3 (UDP)
 *
 * Run: ./ns3 run "scratch/adhoc --dataRate=400kbps"
 */
#include "ns3/applications-module.h"  // ADDED
#include "ns3/command-line.h"
#include "ns3/config.h"
#include "ns3/double.h"
#include "ns3/flow-monitor-module.h"  // ADDED
#include "ns3/internet-stack-helper.h"
#include "ns3/ipv4-address-helper.h"
#include "ns3/log.h"
#include "ns3/mobility-helper.h"
#include "ns3/mobility-model.h"
#include "ns3/string.h"
#include "ns3/yans-wifi-channel.h"
#include "ns3/yans-wifi-helper.h"

using namespace ns3;

NS_LOG_COMPONENT_DEFINE("WifiSimpleAdhoc");

int
main(int argc, char* argv[])
{
    std::string phyMode("DsssRate1Mbps");
    double rss = -80;              // -dBm
    std::string dataRate = "400kbps"; // ADDED: rate of each flow
    double simulationTime = 10;    // ADDED

    CommandLine cmd(__FILE__);
    cmd.AddValue("phyMode", "Wifi Phy mode", phyMode);
    cmd.AddValue("rss", "received signal strength", rss);
    cmd.AddValue("dataRate", "Data rate of each flow", dataRate);
    cmd.Parse(argc, argv);

    // Fix non-unicast data rate to be the same as that of unicast
    Config::SetDefault("ns3::WifiRemoteStationManager::NonUnicastMode", StringValue(phyMode));

    NodeContainer c;
    c.Create(4); // CHANGED: 2 -> 4 nodes

    WifiHelper wifi;
    wifi.SetStandard(WIFI_STANDARD_80211b);

    YansWifiPhyHelper wifiPhy;
    wifiPhy.Set("RxGain", DoubleValue(0));
    wifiPhy.SetPcapDataLinkType(WifiPhyHelper::DLT_IEEE802_11_RADIO);

    YansWifiChannelHelper wifiChannel;
    wifiChannel.SetPropagationDelay("ns3::ConstantSpeedPropagationDelayModel");
    wifiChannel.AddPropagationLoss("ns3::FixedRssLossModel", "Rss", DoubleValue(rss));
    wifiPhy.SetChannel(wifiChannel.Create());

    // Add a mac and disable rate control
    WifiMacHelper wifiMac;
    wifi.SetRemoteStationManager("ns3::ConstantRateWifiManager",
                                 "DataMode",
                                 StringValue(phyMode),
                                 "ControlMode",
                                 StringValue(phyMode));
    // Set it to adhoc mode  (no access point = infrastructure-less)
    wifiMac.SetType("ns3::AdhocWifiMac");
    NetDeviceContainer devices = wifi.Install(wifiPhy, wifiMac, c);

    MobilityHelper mobility;
    Ptr<ListPositionAllocator> positionAlloc = CreateObject<ListPositionAllocator>();
    positionAlloc->Add(Vector(0.0, 0.0, 0.0));
    positionAlloc->Add(Vector(5.0, 0.0, 0.0));
    positionAlloc->Add(Vector(0.0, 5.0, 0.0)); // ADDED: positions for n2, n3
    positionAlloc->Add(Vector(5.0, 5.0, 0.0));
    mobility.SetPositionAllocator(positionAlloc);
    mobility.SetMobilityModel("ns3::ConstantPositionMobilityModel");
    mobility.Install(c);

    InternetStackHelper internet;
    internet.Install(c);

    Ipv4AddressHelper ipv4;
    ipv4.SetBase("10.1.1.0", "255.255.255.0");
    Ipv4InterfaceContainer i = ipv4.Assign(devices);

    // DELETED: raw socket recvSink/source + GenerateTraffic part of the example.
    // ADDED: two flows (Flow block copied from traffic-control.cc, used twice)
    uint32_t payloadSize = 1000;
    uint16_t port = 7;

    // Flow 1 : n0 -> n1
    PacketSinkHelper sink1("ns3::UdpSocketFactory", InetSocketAddress(Ipv4Address::GetAny(), port));
    ApplicationContainer sinkApp1 = sink1.Install(c.Get(1));
    sinkApp1.Start(Seconds(0.0));
    sinkApp1.Stop(Seconds(simulationTime + 0.1));

    OnOffHelper onoff1("ns3::UdpSocketFactory", InetSocketAddress(i.GetAddress(1), port));
    onoff1.SetAttribute("OnTime", StringValue("ns3::ConstantRandomVariable[Constant=1]"));
    onoff1.SetAttribute("OffTime", StringValue("ns3::ConstantRandomVariable[Constant=0]"));
    onoff1.SetAttribute("PacketSize", UintegerValue(payloadSize));
    onoff1.SetAttribute("DataRate", StringValue(dataRate));
    ApplicationContainer apps1 = onoff1.Install(c.Get(0));
    apps1.Start(Seconds(1.0));
    apps1.Stop(Seconds(simulationTime + 0.1));

    // Flow 2 : n2 -> n3
    PacketSinkHelper sink2("ns3::UdpSocketFactory", InetSocketAddress(Ipv4Address::GetAny(), port));
    ApplicationContainer sinkApp2 = sink2.Install(c.Get(3));
    sinkApp2.Start(Seconds(0.0));
    sinkApp2.Stop(Seconds(simulationTime + 0.1));

    OnOffHelper onoff2("ns3::UdpSocketFactory", InetSocketAddress(i.GetAddress(3), port));
    onoff2.SetAttribute("OnTime", StringValue("ns3::ConstantRandomVariable[Constant=1]"));
    onoff2.SetAttribute("OffTime", StringValue("ns3::ConstantRandomVariable[Constant=0]"));
    onoff2.SetAttribute("PacketSize", UintegerValue(payloadSize));
    onoff2.SetAttribute("DataRate", StringValue(dataRate));
    ApplicationContainer apps2 = onoff2.Install(c.Get(2));
    apps2.Start(Seconds(1.5));
    apps2.Stop(Seconds(simulationTime + 0.1));

    FlowMonitorHelper flowmon;
    Ptr<FlowMonitor> monitor = flowmon.InstallAll();

    Simulator::Stop(Seconds(simulationTime + 5));
    Simulator::Run();

    // ADDED: statistics for both flows
    monitor->CheckForLostPackets();
    Ptr<Ipv4FlowClassifier> classifier = DynamicCast<Ipv4FlowClassifier>(flowmon.GetClassifier());
    std::map<FlowId, FlowMonitor::FlowStats> stats = monitor->GetFlowStats();
    for (auto it = stats.begin(); it != stats.end(); ++it)
    {
        Ipv4FlowClassifier::FiveTuple t = classifier->FindFlow(it->first);
        std::cout << "Flow " << it->first << " (" << (t.protocol == 6 ? "TCP" : "UDP") << ")  "
                  << t.sourceAddress << " -> " << t.destinationAddress << std::endl;
        std::cout << "  Tx Packets      : " << it->second.txPackets << std::endl;
        std::cout << "  Rx Packets      : " << it->second.rxPackets << std::endl;
        std::cout << "  Packets Dropped : " << it->second.txPackets - it->second.rxPackets
                  << std::endl;
        if (it->second.rxPackets > 0)
        {
            std::cout << "  Throughput      : "
                      << it->second.rxBytes * 8.0 /
                             (it->second.timeLastRxPacket.GetSeconds() -
                              it->second.timeFirstTxPacket.GetSeconds()) /
                             1000
                      << " Kbps" << std::endl;
            std::cout << "  Mean Delay      : "
                      << it->second.delaySum.GetSeconds() / it->second.rxPackets * 1000 << " ms"
                      << std::endl;
        }
    }

    Simulator::Destroy();
    return 0;
}

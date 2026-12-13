/*
 * DCN Lab - Exercise 6B: TCP and UDP over a 4-node point-to-point network
 * Links: n0-n2, n1-n2, n2-n3.  TCP agent n0 -> n3, UDP agent n1 -> n3.
 * Change the parameters and determine the number of packets sent by TCP/UDP.
 *
 * Base file : ns-3.xx/examples/traffic-control/traffic-control.cc
 *
 *   n0 (TCP source)
 *        \  10.1.1.0
 *         \
 *          n2 ------------------ n3 (TCP sink :7, UDP sink :9)
 *         /       10.1.3.0
 *        /  10.1.2.0
 *   n1 (UDP source)
 *
 * Run: ./ns3 run "scratch/tcp-udp --tcpRate=5Mbps --udpRate=5Mbps"
 */
#include "ns3/applications-module.h"
#include "ns3/core-module.h"
#include "ns3/flow-monitor-module.h"
#include "ns3/internet-module.h"
#include "ns3/network-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/traffic-control-module.h"

using namespace ns3;

NS_LOG_COMPONENT_DEFINE("TrafficControlExample");

int
main(int argc, char* argv[])
{
    double simulationTime = 10; // seconds
    std::string tcpRate = "5Mbps";    // parameter to change
    std::string udpRate = "5Mbps";    // parameter to change
    std::string bandwidth = "10Mbps"; // parameter to change

    CommandLine cmd(__FILE__);
    cmd.AddValue("tcpRate", "Data rate of the TCP application", tcpRate);
    cmd.AddValue("udpRate", "Data rate of the UDP application", udpRate);
    cmd.AddValue("bandwidth", "Bandwidth of every link", bandwidth);
    cmd.Parse(argc, argv);

    NodeContainer nodes;
    nodes.Create(4);

    PointToPointHelper pointToPoint;
    pointToPoint.SetDeviceAttribute("DataRate", StringValue(bandwidth));
    pointToPoint.SetChannelAttribute("Delay", StringValue("2ms"));

    NetDeviceContainer d02 = pointToPoint.Install(nodes.Get(0), nodes.Get(2)); // n0-n2
    NetDeviceContainer d12 = pointToPoint.Install(nodes.Get(1), nodes.Get(2)); // n1-n2
    NetDeviceContainer d23 = pointToPoint.Install(nodes.Get(2), nodes.Get(3)); // n2-n3

    InternetStackHelper stack;
    stack.Install(nodes);

    Ipv4AddressHelper address;
    address.SetBase("10.1.1.0", "255.255.255.0");
    Ipv4InterfaceContainer i02 = address.Assign(d02);
    address.SetBase("10.1.2.0", "255.255.255.0");
    Ipv4InterfaceContainer i12 = address.Assign(d12);
    address.SetBase("10.1.3.0", "255.255.255.0");
    Ipv4InterfaceContainer i23 = address.Assign(d23); // n3 = i23.GetAddress(1)

    Ipv4GlobalRoutingHelper::PopulateRoutingTables();

    uint32_t payloadSize = 1448;
    Config::SetDefault("ns3::TcpSocket::SegmentSize", UintegerValue(payloadSize));

    // ---- TCP flow: n0 -> n3 (port 7) ----
    uint16_t port = 7;
    Address localAddress(InetSocketAddress(Ipv4Address::GetAny(), port));
    PacketSinkHelper packetSinkHelper("ns3::TcpSocketFactory", localAddress);
    ApplicationContainer sinkApp = packetSinkHelper.Install(nodes.Get(3));
    sinkApp.Start(Seconds(0.0));
    sinkApp.Stop(Seconds(simulationTime + 0.1));

    OnOffHelper onoff("ns3::TcpSocketFactory", Ipv4Address::GetAny());
    onoff.SetAttribute("OnTime", StringValue("ns3::ConstantRandomVariable[Constant=1]"));
    onoff.SetAttribute("OffTime", StringValue("ns3::ConstantRandomVariable[Constant=0]"));
    onoff.SetAttribute("PacketSize", UintegerValue(payloadSize));
    onoff.SetAttribute("DataRate", StringValue(tcpRate));
    onoff.SetAttribute("Remote", AddressValue(InetSocketAddress(i23.GetAddress(1), port)));
    ApplicationContainer apps = onoff.Install(nodes.Get(0));
    apps.Start(Seconds(1.0));
    apps.Stop(Seconds(simulationTime + 0.1));

    // ---- UDP flow: n1 -> n3 (port 9) ----
    uint16_t port1 = 9;
    Address localAddress1(InetSocketAddress(Ipv4Address::GetAny(), port1));
    PacketSinkHelper packetSinkHelper1("ns3::UdpSocketFactory", localAddress1);
    ApplicationContainer sinkApp1 = packetSinkHelper1.Install(nodes.Get(3));
    sinkApp1.Start(Seconds(0.0));
    sinkApp1.Stop(Seconds(simulationTime + 0.1));

    OnOffHelper onoff1("ns3::UdpSocketFactory", Ipv4Address::GetAny());
    onoff1.SetAttribute("OnTime", StringValue("ns3::ConstantRandomVariable[Constant=1]"));
    onoff1.SetAttribute("OffTime", StringValue("ns3::ConstantRandomVariable[Constant=0]"));
    onoff1.SetAttribute("PacketSize", UintegerValue(payloadSize));
    onoff1.SetAttribute("DataRate", StringValue(udpRate));
    onoff1.SetAttribute("Remote", AddressValue(InetSocketAddress(i23.GetAddress(1), port1)));
    ApplicationContainer apps1 = onoff1.Install(nodes.Get(1));
    apps1.Start(Seconds(1.5));
    apps1.Stop(Seconds(simulationTime + 0.1));

    FlowMonitorHelper flowmon;
    Ptr<FlowMonitor> monitor = flowmon.InstallAll();

    Simulator::Stop(Seconds(simulationTime + 5));
    Simulator::Run();

    // ---- Statistics for every flow ----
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
                             1000000
                      << " Mbps" << std::endl;
        }
    }

    Simulator::Destroy();
    return 0;
}

/*
 * DCN Lab - Exercise 5B: CDR over UDP
 * Wired network with duplex links between 'n' nodes, Constant Data Rate (CDR)
 * traffic over UDP. Set the queue size, vary the bandwidth, find packets dropped.
 *
 * Base file : ns-3.xx/examples/traffic-control/traffic-control.cc
 *
 *   n0 ---------------- n1 ---------------- n2
 *        10.1.1.0             10.1.2.0
 *   OnOff (UDP, CDR)                     PacketSink
 *
 * Run: ./ns3 run "scratch/cdr-udp --bandwidth=10Mbps --queueSize=100p"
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
    std::string transportProt = "Udp";   // CHANGED: "Tcp" -> "Udp"
    std::string socketType;
    std::string bandwidth = "10Mbps";    // ADDED: vary the bandwidth
    std::string queueSize = "100p";      // ADDED: set the queue size

    CommandLine cmd(__FILE__);
    cmd.AddValue("transportProt", "Transport protocol to use: Tcp, Udp", transportProt);
    cmd.AddValue("bandwidth", "Link bandwidth (e.g. 10Mbps)", bandwidth);
    cmd.AddValue("queueSize", "Queue size in packets (e.g. 100p)", queueSize);
    cmd.Parse(argc, argv);

    if (transportProt == "Tcp")
    {
        socketType = "ns3::TcpSocketFactory";
    }
    else
    {
        socketType = "ns3::UdpSocketFactory";
    }

    NodeContainer nodes;
    nodes.Create(3); // CHANGED: 2 -> 3 nodes

    PointToPointHelper pointToPoint;
    pointToPoint.SetDeviceAttribute("DataRate", StringValue(bandwidth));
    pointToPoint.SetChannelAttribute("Delay", StringValue("2ms"));
    pointToPoint.SetQueue("ns3::DropTailQueue", "MaxSize", StringValue(queueSize));

    NetDeviceContainer devices;
    devices = pointToPoint.Install(nodes.Get(0), nodes.Get(1)); // link n0-n1

    NetDeviceContainer devices1;
    devices1 = pointToPoint.Install(nodes.Get(1), nodes.Get(2)); // ADDED: link n1-n2

    InternetStackHelper stack;
    stack.Install(nodes);

    // DELETED: TrafficControlHelper (RED queue disc) block and its trace callbacks

    Ipv4AddressHelper address;
    address.SetBase("10.1.1.0", "255.255.255.0");
    Ipv4InterfaceContainer interfaces = address.Assign(devices);

    address.SetBase("10.1.2.0", "255.255.255.0"); // ADDED: second subnet
    Ipv4InterfaceContainer interfaces1 = address.Assign(devices1);

    Ipv4GlobalRoutingHelper::PopulateRoutingTables(); // ADDED: routing (from third.cc)

    // ADDED: ns-3 silently puts its own big queue (FqCoDel, 10240p) on every link.
    // Remove it, so that the DropTail queue size set above really decides drops.
    TrafficControlHelper tch;
    tch.Uninstall(devices);
    tch.Uninstall(devices1);

    // Flow
    uint16_t port = 7;
    Address localAddress(InetSocketAddress(Ipv4Address::GetAny(), port));
    PacketSinkHelper packetSinkHelper(socketType, localAddress);
    ApplicationContainer sinkApp = packetSinkHelper.Install(nodes.Get(2)); // CHANGED: sink on n2

    sinkApp.Start(Seconds(0.0));
    sinkApp.Stop(Seconds(simulationTime + 0.1));

    uint32_t payloadSize = 1448;
    Config::SetDefault("ns3::TcpSocket::SegmentSize", UintegerValue(payloadSize));

    OnOffHelper onoff(socketType, Ipv4Address::GetAny());
    onoff.SetAttribute("OnTime", StringValue("ns3::ConstantRandomVariable[Constant=1]"));
    onoff.SetAttribute("OffTime", StringValue("ns3::ConstantRandomVariable[Constant=0]"));
    onoff.SetAttribute("PacketSize", UintegerValue(payloadSize));
    onoff.SetAttribute("DataRate", StringValue("50Mbps")); // bit/s
    ApplicationContainer apps;

    InetSocketAddress rmt(interfaces1.GetAddress(1), port); // CHANGED: n2's address
    rmt.SetTos(0xb8);
    AddressValue remoteAddress(rmt);
    onoff.SetAttribute("Remote", remoteAddress);
    apps.Add(onoff.Install(nodes.Get(0))); // CHANGED: sender is n0
    apps.Start(Seconds(1.0));
    apps.Stop(Seconds(simulationTime + 0.1));

    FlowMonitorHelper flowmon;
    Ptr<FlowMonitor> monitor = flowmon.InstallAll();

    Simulator::Stop(Seconds(simulationTime + 5));
    Simulator::Run();

    Ptr<Ipv4FlowClassifier> classifier = DynamicCast<Ipv4FlowClassifier>(flowmon.GetClassifier());
    std::map<FlowId, FlowMonitor::FlowStats> stats = monitor->GetFlowStats();
    std::cout << std::endl << "*** Flow monitor statistics ***" << std::endl;
    std::cout << "  Bandwidth / Queue:  " << bandwidth << " / " << queueSize << std::endl;
    std::cout << "  Tx Packets/Bytes:   " << stats[1].txPackets << " / " << stats[1].txBytes
              << std::endl;
    std::cout << "  Offered Load: "
              << stats[1].txBytes * 8.0 /
                     (stats[1].timeLastTxPacket.GetSeconds() -
                      stats[1].timeFirstTxPacket.GetSeconds()) /
                     1000000
              << " Mbps" << std::endl;
    std::cout << "  Rx Packets/Bytes:   " << stats[1].rxPackets << " / " << stats[1].rxBytes
              << std::endl;
    std::cout << "  Packets Dropped (Tx - Rx):   " << stats[1].txPackets - stats[1].rxPackets
              << std::endl; // ADDED: answer to "find the number of packets dropped"
    std::cout << "  Throughput: "
              << stats[1].rxBytes * 8.0 /
                     (stats[1].timeLastRxPacket.GetSeconds() -
                      stats[1].timeFirstRxPacket.GetSeconds()) /
                     1000000
              << " Mbps" << std::endl;
    std::cout << "  Mean delay:   " << stats[1].delaySum.GetSeconds() / stats[1].rxPackets
              << " s" << std::endl;

    Simulator::Destroy();
    return 0; // DELETED: "Application statistics" and "TC Layer statistics" (q no longer exists)
}

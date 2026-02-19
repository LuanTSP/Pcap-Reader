#pragma once

#include "puma_template.h"
#include "Database.h"

// forward declartion of database records
struct rcdMDSecurityList;
struct rcdRelatedSym;
struct rcdApplID;
struct rcdFeedType;
struct rcdSecurityAltID;
struct rcdSecurityUnderlying;
struct rcdInstrAttrib;
struct rcdTickRule;
struct rcdLeg;
struct rcdLot;

struct rcdMDSnapshotFullRefresh_153;
struct rcdMDSnapshotEntry_153;
struct rcdMDEntryUnderlying;

struct rcdMDIncrRefresh_152;
struct rcdMDIncrEntry_152;


typedef puma_template::MDSecurityList_155_cref::RelatedSym_element_cref::ApplIDs_cref ApplIDs_ref;
typedef puma_template::MDSecurityList_155_cref::RelatedSym_element_cref::ApplIDs_element_cref::FeedTypes_cref FeedTypes_ref;
typedef puma_template::MDSecurityList_155_cref::RelatedSym_element_cref::SecurityAltIDs_cref  SecurityAltIDs_ref;
typedef puma_template::MDSecurityList_155_cref::RelatedSym_element_cref::Underlyings_cref Underlyings_ref;
typedef puma_template::MDSecurityList_155_cref::RelatedSym_element_cref::InstrAttrib_cref Attribs_ref;
typedef puma_template::MDSecurityList_155_cref::RelatedSym_element_cref::TickRules_cref TickRules_ref;
typedef puma_template::MDSecurityList_155_cref::RelatedSym_element_cref::Legs_cref Legs_ref;
typedef puma_template::MDSecurityList_155_cref::RelatedSym_element_cref::Lots_cref Lots_ref;

typedef puma_template::MDSnapshotFullRefresh_153_cref::MDEntries_cref MDSnapshotEntries_ref;
typedef puma_template::MDSnapshotFullRefresh_153_cref::MDEntries_element_cref::Underlyings_cref SnapUnderlyings_ref;

typedef puma_template::MDIncRefresh_152_cref::MDEntries_cref MDIncrEntries_ref;
typedef puma_template::MDIncRefresh_152_cref::MDEntries_element_cref::Underlyings_cref IncrUnderlyings_ref;


class GeneralDB : public Database
{
public:
	void Write() override;
	void OnMessage(uint32_t channelID, const mfast::message_cref& ref);	
	void Release() override;
	void PrintDBStatistics() override;	
	~GeneralDB() override;

private:
	void AddSecurity(uint32_t channelID, const mfast::message_cref& ref);
	void AddRelatedSym(uint32_t parentID, const mfast::message_cref& ref);
	void AddApplIDs(uint32_t parentID, const ApplIDs_ref&  ref);
	void AddFeedTypes(uint32_t parentID, const FeedTypes_ref& ref);
	void AddSecurityAltIDs(uint32_t parentID, const SecurityAltIDs_ref& ref);
	void AddSecurityUnderlyings(uint32_t parentID, const Underlyings_ref& ref);
	void AddInstrAttrib(uint32_t parentID, const Attribs_ref& ref);
	void AddTickRules(uint32_t parentID, const TickRules_ref& ref);
	void AddLegs(uint32_t parentID, const Legs_ref& ref);
	void AddLots(uint32_t parentID, const Lots_ref& ref);
	

	void AddMDSnapshot(uint32_t channelID, const mfast::message_cref& ref);
	void AddSnapshotMDEntries(uint32_t parentID, const MDSnapshotEntries_ref& ref);
	void AddSnapshotUnderlyings(uint32_t parentID, SnapUnderlyings_ref& ref);

	void AddIncremental(uint32_t channelID, const mfast::message_cref& ref);
	void AddIncrementalMDEntries(uint32_t parentID, MDIncrEntries_ref& ref);
	void AddIncrementalUnderlyings(uint32_t parentID, IncrUnderlyings_ref& ref);
		
	void WriteMDSecurityList();
	void WriteRelatedSym();
	void WriteApplIDs();
	void WriteFeedTypes();
	void WriteSecurityAltIDs();
	void WriteSecurityUnderlyings();
	void WriteInstrAttrib();
	void WriteTickRules();
	void WriteLegs();
	void WriteLots();

	void WriteMDSnapshot();
	void WriteMDSnapshotEntries();
	void WriteSnapshorMDEntryUnderlyings();

	void WriteIncremental();
	void WriteMDIncrementalEntries();
	void WriteMDIncrementalEntryUnderlyings();

	std::vector<rcdMDSecurityList> tblMDSecurityList;
	std::vector<rcdRelatedSym> tblRelatedSym;
	std::vector<rcdApplID> tblApplIDs;
	std::vector<rcdFeedType> tblFeedTypes;
	std::vector<rcdSecurityAltID> tblSecurityAltIDs;
	std::vector<rcdSecurityUnderlying> tblSecurityUnderlyings;
	std::vector<rcdInstrAttrib> tblInstrAttribs;
	std::vector<rcdTickRule> tblTickRules;
	std::vector<rcdLeg> tblLegs;
	std::vector<rcdLot> tblLots;

	std::vector<rcdMDSnapshotFullRefresh_153> tblMDSnapshotFullRefresh;
	std::vector<rcdMDSnapshotEntry_153> tblMDSnapshotEntries;
	std::vector<rcdMDEntryUnderlying>  tblMDSnapshotEntryUnderlyings;
	std::vector<rcdMDIncrRefresh_152> tblMDIncrRefresh;
	std::vector<rcdMDIncrEntry_152> tblMDIncrEntries;
	std::vector<rcdMDEntryUnderlying> tblMDIncrEntryUnderlyings;

	const uint32_t INCR_PROGRESS_TICKER = 250'000;
};


struct rcdMDSecurityList
{
	uint32_t ID;
	uint32_t ChannelID;
	uint32_t MsgSeqNum;
	std::string SendingTime;
	uint32_t TotNoRelatedSym;
	std::string LastFragment;
	uint32_t NoRelatedSym;

};

// Instruments records
struct rcdRelatedSym
{
	uint32_t ID;
	uint32_t ParentID;
	uint64_t SecurityID;
	std::string Symbol;
	uint32_t NoApplIDs;
	uint32_t NoSecurityAltIDs;			// optional
	uint32_t NoUnderlyings;				// opt
	int32_t  ImpliedMarketIndicator;	//opt
	uint32_t NoInstrAttrib;				// opt
	uint32_t NoTickRules;				// opt
	uint32_t NoLegs;					// opt
	std::string SecurityUpdateAction;
	uint32_t NoLots;					// opt
	double MinPriceIncrement;			// opt
	uint32_t TickSizeDenominator;		// opt
	double PriceDevisor;				// opt
	uint32_t MinOrderQty;				// opt
	uint64_t MaxOrderQty;				// opt
	int32_t MultiLegModel;				// opt
	int32_t MultiLegPriceMethod;		// opt
	std::string Currency;				// opt
	std::string SettlCurrency;			// opt
	int32_t Product;
	std::string SecurityType;
	std::string SecuritySubType;
	std::string SecurityStrategyType;	// opt
	std::string Asset;					// opt
	std::string SecurityDesc;
	uint64_t NoShareIssued;				// opt
	uint32_t MaturityDate;				// opt
	uint32_t MaturityMonthYear;			// opt
	double StrikePrice;					// opt
	std::string StrikeCurrency;			// opt
	int32_t ExcerciseStyle;				// opt
	int32_t PutOrCalll;					// opt
	double ContractMultipler;			//opt
	uint32_t ContractSettlMonth;		//opt
	std::string CFICode;
	std::string CountryOfIssue;
	uint32_t IssueDate;
	uint32_t DatedDate;					// opt
	uint32_t StartDate;					// opt
	uint32_t EndDate;					// opt
	std::string SettlType;				// opt
	uint32_t SettlDate;					// opt
	uint64_t SecurityValidityTimestamp;
	std::string MarketSegmentID;		// opt
	std::string GovernanceIndicator;	// opt
	int32_t CorporateActionEventID;		// opt
	std::string SecurityGroup;
	int32_t SecurityMatchType;			// opt
	uint64_t MinCrossQty;				// opt

};

struct rcdApplID
{
	uint32_t ID;
	uint32_t ParentID;
	std::string ApplID;
	uint32_t NoFeedTypes;
};

struct rcdFeedType
{
	uint32_t ID;
	uint32_t ParentID;
	std::string MDFeedType;
	uint32_t MarketDepth;
	
};

struct rcdSecurityAltID
{
	uint32_t ID;
	uint32_t ParentID;
	std::string SecurityAltID;
	std::string SecurityAltIDSource;
};

struct rcdSecurityUnderlying
{
	uint32_t ID;
	uint32_t ParentID;
	std::string UnderlyingSymbol;
	uint64_t UnderlyingSecurityID;
	double IndexPct;
	double IndexTheoreticalQty;
	
};

struct rcdInstrAttrib
{
	uint32_t ID;
	uint32_t ParentID;
	int32_t InstrAttribType;
	std::string InstrAttribValue;

};

struct rcdTickRule
{
	uint32_t ID;
	uint32_t ParentID;
	double StartTickPriceRange;
	double EndTickPriceRange;
	double TickIncrement;
	int32_t TickRuleType;
};

struct rcdLeg
{
	uint32_t ID;
	uint32_t ParentID;
	std::string LegSymbol;
	uint64_t LegSecurityID;
	double LegRatioQty;
	std::string LegSecurityType;
	int32_t LegSide;
};

struct rcdLot
{
	uint32_t ID;
	uint32_t ParentID;
	int32_t LotType;
	uint32_t MinLotSize;
};


// Snapshot records
struct rcdMDSnapshotFullRefresh_153
{
	uint32_t ID;
	uint32_t ChannelID;
	uint32_t MsgSeqNum;
	uint64_t SendingTime;
	uint32_t LastMsgSeqNumProcessed;
	uint32_t TotNumReports;
	uint32_t TradeDate;
	std::string MDReqID;
	int32_t MarketDepth;
	uint32_t RptSeq;
	uint64_t SecurityID;
	uint32_t NoMDEntries;

};

struct rcdMDSnapshotEntry_153
{
	uint32_t ID;
	uint32_t ParentID;

	std::string MDEntryType;
	std::string Currency;
	double MDEntryPx;
	double MDEntryInterestRate;
	uint32_t IndexSeq;
    int64_t MDEntrySize;
	int64_t TradeVolume;
	uint64_t MDEntryDate;
	std::string MDEntryTime;
	uint32_t MDInsertDate;
	uint32_t MDInsertTime;
	std::string TickDirection;
	double NetChgPrevDay;
	std::string MDStreamID; 
	double PriceDelta;
	double FirstPx;
	double	LastPx;
	std::string PriceType;
	std::string TradingSessionSubID;
	uint32_t SecurityTradingStatus;
	uint64_t  TradSesOpenTime;
	uint32_t TradingSessionID;
	uint32_t SecurityTradingEvent;
	std::string TradeCondition;
	uint32_t OpenCloseSettlFlag;
	std::string OrderID;
	std::string	TradeID;
	std::string MDEntryParty; // buyer or seller  
	std::string QuoteCondition;
	uint32_t NumberOfOrders;
	uint32_t MDEntryPositionNo;
	uint32_t SellerDays;
	uint32_t SettPriceType;
	uint32_t LastTradeDate;
	uint32_t PriceAdjustmentMethod;
	uint32_t PriceLimitType;
	double  LowLimitPrice;
	double HighLimitPrice;
	uint32_t PriceBandMidpointPriceType;
	uint64_t AvgDailyTradedQty;
	uint64_t ExpireDate;
	uint64_t EarlyTermination;
	uint32_t BTBCertIndicator;
	uint32_t BTBContractInfo;
	uint32_t BTBGraceDate;
	uint64_t MaxTradeVol;
	std::string PriceBandType;
	uint32_t NoUnderlyings;

};

struct rcdMDEntryUnderlying
{
	uint32_t ID;
	uint32_t ParentID;
	uint64_t UnderlyingSecurityID;
	double UnderlyingPx;
	uint32_t UnderlyingPxType;
};


struct rcdMDIncrRefresh_152
{
	uint32_t ID;
	uint32_t ChannelID;
	uint32_t MsgSeqNum;
	uint64_t SendingTime;
	uint32_t TradeDate;
	uint32_t NoMDEntries;
};


struct rcdMDIncrEntry_152
{
	uint32_t ID;
	uint32_t ParentID;
	uint32_t MDUpdateAction;
	std::string MDEntryType;
	uint64_t SecurityID;
	uint32_t RptSeq;
	std::string QuoteCondition;
	double MDEntryPx;
	double MDEntryInterestRate;
	uint32_t NumberOfOrders;
	std::string PriceType;
	uint32_t MDEntryTime;
	int64_t MDEntrySize;
	uint32_t MDEntryDate;
	uint32_t MDInsertDate;
	uint32_t MDInsertTime;
	std::string MDStreamID;
	double PriceDelta;
	double FirstPx;
	double LastPx;
	std::string Currency;
	double NetChgPrevDay;
	uint32_t SellerDays;
	uint64_t TradeVolume;
	std::string TickDirection;
	std::string TradeCondition;
	uint32_t TradingSessionID;
	uint32_t OpenCloseSettlFlag;
	std::string OrderID;
	std::string TradeID;
	std::string MDEntryParty;
	uint32_t MDEntryPositionNo;
	uint32_t SettPriceType;
	uint32_t LastTradeDate;
	uint32_t PriceAdjustmentMethod;
	std::string PriceBandType;
	uint32_t PriceLimitType;
	double LowLimitPrice;
	double HighLimitPrice;
	double TradingReferencePrice;
	uint32_t PriceBandMidpointPriceType;
	uint64_t AvgDailyTradedQty;
	uint64_t ExpireDate;
	uint64_t EarlyTermination;
	uint32_t BTBCertIndicator;
	uint32_t BTBContractInfo;
	uint32_t BTBGraceDate;
	uint64_t MaxTradeVol;
	uint64_t IndexSeq;
	uint32_t NoUnderlyings;	

};